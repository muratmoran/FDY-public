#include "fuzzy_ops.h"

#include <algorithm>
#include <cmath>
#include <limits>

namespace {

inline double ClampDouble(double v, double lo, double hi) {
  if (v < lo) return lo;
  if (v > hi) return hi;
  return v;
}

inline int ClampInt(int v, int lo, int hi) {
  if (v < lo) return lo;
  if (v > hi) return hi;
  return v;
}

inline double Log2(double x) {
  return std::log(x) / std::log(2.0);
}

fdy::FuzzyNumber FromC(const FuzzyNumberC &in) {
  return fdy::FuzzyNumber(
      static_cast<double>(in.mean_q),
      fdy::FuzzyNumber::DequantizeSigma(in.sigma_q),
      in.domain_min,
      in.domain_max);
}

FuzzyNumberC ToC(const fdy::FuzzyNumber &in) {
  FuzzyNumberC out;
  out.mean_q = in.mean_q();
  out.sigma_q = in.sigma_q();
  out.domain_min = in.domain_min();
  out.domain_max = in.domain_max();
  return out;
}

}  // namespace

namespace fdy {

FuzzyNumber FuzzyIntersection(const FuzzyNumber &a, const FuzzyNumber &b) {
  const double m1 = a.mean();
  const double m2 = b.mean();
  const double s1 = std::max(0.01, a.sigma());
  const double s2 = std::max(0.01, b.sigma());

  const double v1 = s1 * s1;
  const double v2 = s2 * s2;
  const double new_var = 1.0 / (1.0 / v1 + 1.0 / v2);
  const double new_mean = new_var * (m1 / v1 + m2 / v2);
  const double new_sigma = std::sqrt(new_var);

  const int dmin = std::max(a.domain_min(), b.domain_min());
  const int dmax = std::min(a.domain_max(), b.domain_max());
  return FuzzyNumber(new_mean, new_sigma, dmin, dmax);
}

FuzzyNumber FuzzyEncrypt(const FuzzyNumber &key,
                         const FuzzyNumber &msg,
                         const std::vector<double> &alpha_cuts) {
  // Extension principle approximation using alpha-cut interval arithmetic.
  const int dmin = std::max(key.domain_min(), msg.domain_min());
  const int dmax = std::min(key.domain_max(), msg.domain_max());

  int best_lo = dmin;
  int best_hi = dmax;
  int alpha05_lo = dmin;
  int alpha05_hi = dmax;

  for (double alpha : alpha_cuts) {
    alpha = ClampDouble(alpha, 0.0, 1.0);
    const int k_lo = key.AlphaCutLower(alpha);
    const int k_hi = key.AlphaCutUpper(alpha);
    const int m_lo = msg.AlphaCutLower(alpha);
    const int m_hi = msg.AlphaCutUpper(alpha);

    int y_min = std::numeric_limits<int>::max();
    int y_max = std::numeric_limits<int>::min();

    for (int k = k_lo; k <= k_hi; ++k) {
      for (int m = m_lo; m <= m_hi; ++m) {
        // Surrogate encryption transform for extension principle lifting.
        const int y = k ^ m;
        y_min = std::min(y_min, y);
        y_max = std::max(y_max, y);
      }
    }

    y_min = ClampInt(y_min, dmin, dmax);
    y_max = ClampInt(y_max, dmin, dmax);

    if (std::abs(alpha - 1.0) < 1e-9) {
      best_lo = y_min;
      best_hi = y_max;
    }
    if (std::abs(alpha - 0.5) < 1e-9) {
      alpha05_lo = y_min;
      alpha05_hi = y_max;
    }
  }

  const double center = 0.5 * static_cast<double>(best_lo + best_hi);

  double sigma_from_cuts = 0.01;
  const double half_width = 0.5 * static_cast<double>(std::max(0, alpha05_hi - alpha05_lo));
  const double denom = std::sqrt(-2.0 * std::log(0.5));
  if (half_width > 0.0 && denom > 0.0) {
    sigma_from_cuts = half_width / denom;
  }

  const double sigma = std::max(std::max(key.sigma(), msg.sigma()), sigma_from_cuts);
  return FuzzyNumber(center, sigma, dmin, dmax);
}

double FuzzyEntropy(const FuzzyNumber &value) {
  // Discrete Shannon entropy over quantized support (normalized to [0,1]).
  double entropy = 0.0;
  double weight_sum = 0.0;
  const double membership_scale =
      static_cast<double>(std::max(1, FuzzyNumber::kMembershipLevels - 1));
  const int n = value.domain_max() - value.domain_min() + 1;
  if (n <= 0) return 0.0;

  for (int x = value.domain_min(); x <= value.domain_max(); ++x) {
    const double mu =
        static_cast<double>(value.MembershipLevel(x)) / membership_scale;
    weight_sum += mu;
  }
  if (weight_sum <= 0.0) return 0.0;

  for (int x = value.domain_min(); x <= value.domain_max(); ++x) {
    const double mu =
        static_cast<double>(value.MembershipLevel(x)) / membership_scale;
    if (mu <= 0.0) continue;
    const double p = mu / weight_sum;
    entropy += -p * Log2(p);
  }

  const double normalizer = Log2(static_cast<double>(n));
  return (normalizer > 0.0) ? (entropy / normalizer) : 0.0;
}

LeakResult LeakInformation(const FuzzyNumber &current_key,
                           double observed_value,
                           double noise_sigma) {
  const FuzzyNumber leak(observed_value,
                         std::max(0.01, noise_sigma),
                         current_key.domain_min(),
                         current_key.domain_max());
  const FuzzyNumber updated = FuzzyIntersection(current_key, leak);

  const int support_before = current_key.AlphaSupportSize(0.5);
  const int support_after = updated.AlphaSupportSize(0.5);

  const double hartley_before = (support_before > 0) ? Log2(static_cast<double>(support_before)) : 0.0;
  const double hartley_after = (support_after > 0) ? Log2(static_cast<double>(support_after)) : 0.0;
  const double hartley_drop = hartley_before - hartley_after;

  LeakResult out;
  out.updated_key = updated;
  out.entropy_before = FuzzyEntropy(current_key);
  out.entropy_after = FuzzyEntropy(updated);
  out.support_before_alpha05 = support_before;
  out.support_after_alpha05 = support_after;
  out.hartley_drop_bits = hartley_drop;
  out.one_bit_leak = (support_before > 0) && (support_after * 2 <= support_before);
  return out;
}

}  // namespace fdy

extern "C" {

FuzzyNumberC FDY_FuzzyIntersection(FuzzyNumberC a, FuzzyNumberC b) {
  return ToC(fdy::FuzzyIntersection(FromC(a), FromC(b)));
}

FuzzyNumberC FDY_FuzzyEncrypt(FuzzyNumberC key, FuzzyNumberC msg) {
  return ToC(fdy::FuzzyEncrypt(FromC(key), FromC(msg)));
}

double FDY_FuzzyEntropy(FuzzyNumberC value) {
  return fdy::FuzzyEntropy(FromC(value));
}

LeakResultC FDY_LeakInformation(FuzzyNumberC current_key,
                                double observed_value,
                                double noise_sigma) {
  const fdy::LeakResult native =
      fdy::LeakInformation(FromC(current_key), observed_value, noise_sigma);
  LeakResultC out;
  out.updated_key = ToC(native.updated_key);
  out.entropy_before = native.entropy_before;
  out.entropy_after = native.entropy_after;
  out.support_before_alpha05 = native.support_before_alpha05;
  out.support_after_alpha05 = native.support_after_alpha05;
  out.hartley_drop_bits = native.hartley_drop_bits;
  out.one_bit_leak = native.one_bit_leak ? 1 : 0;
  return out;
}

}  // extern "C"
