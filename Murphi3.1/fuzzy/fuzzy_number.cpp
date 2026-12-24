#include "fuzzy_number.h"

#include <algorithm>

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

int SigmaScale() {
  int scale = 1;
  for (int i = 0; i < FDY_SIGMA_DECIMALS; ++i) {
    scale *= 10;
  }
  return scale;
}

int MembershipScale() {
  const int levels = std::max(2, fdy::FuzzyNumber::kMembershipLevels);
  return levels - 1;
}

}  // namespace

namespace fdy {

FuzzyNumber::FuzzyNumber()
    : mean_q_(kDefaultDomainMin),
      sigma_q_(QuantizeSigma(64.0)),
      domain_min_(kDefaultDomainMin),
      domain_max_(kDefaultDomainMax) {}

FuzzyNumber::FuzzyNumber(double mean,
                         double sigma,
                         int domain_min,
                         int domain_max)
    : mean_q_(QuantizeMean(mean, domain_min, domain_max)),
      sigma_q_(QuantizeSigma(sigma)),
      domain_min_(domain_min),
      domain_max_(domain_max) {}

int FuzzyNumber::QuantizeMean(double mean, int domain_min, int domain_max) {
  if (domain_min > domain_max) {
    const int tmp = domain_min;
    domain_min = domain_max;
    domain_max = tmp;
  }
  const double clamped = ClampDouble(mean, static_cast<double>(domain_min), static_cast<double>(domain_max));
  return ClampInt(static_cast<int>(std::floor(clamped + 0.5)), domain_min, domain_max);
}

int FuzzyNumber::QuantizeSigma(double sigma) {
  // real(4,n)-style quantization with compile-time decimal digits.
  const double clamped = ClampDouble(sigma, 0.01, 255.00);
  const double scale = static_cast<double>(SigmaScale());
  return static_cast<int>(std::floor(clamped * scale + 0.5));
}

double FuzzyNumber::DequantizeSigma(int sigma_q) {
  const int scale = SigmaScale();
  return static_cast<double>(ClampInt(sigma_q, 1, 255 * scale)) /
         static_cast<double>(scale);
}

double FuzzyNumber::Membership(int x) const {
  if (x < domain_min_ || x > domain_max_) {
    return 0.0;
  }
  const double s = sigma();
  const double d = static_cast<double>(x - mean_q_);
  const double exponent = -(d * d) / (2.0 * s * s);
  return std::exp(exponent);
}

int FuzzyNumber::MembershipLevel(int x) const {
  const double raw = Membership(x);
  const int scale = MembershipScale();
  const int level = static_cast<int>(std::floor(raw * scale + 0.5));
  return ClampInt(level, 0, scale);
}

int FuzzyNumber::AlphaCutLower(double alpha) const {
  alpha = ClampDouble(alpha, 0.0, 1.0);
  if (alpha <= 0.0) {
    return domain_min_;
  }
  if (alpha >= 1.0) {
    return mean_q_;
  }
  const double radius = sigma() * std::sqrt(-2.0 * std::log(alpha));
  const int lo = static_cast<int>(std::floor(mean_q_ - radius));
  return ClampInt(lo, domain_min_, domain_max_);
}

int FuzzyNumber::AlphaCutUpper(double alpha) const {
  alpha = ClampDouble(alpha, 0.0, 1.0);
  if (alpha <= 0.0) {
    return domain_max_;
  }
  if (alpha >= 1.0) {
    return mean_q_;
  }
  const double radius = sigma() * std::sqrt(-2.0 * std::log(alpha));
  const int hi = static_cast<int>(std::ceil(mean_q_ + radius));
  return ClampInt(hi, domain_min_, domain_max_);
}

int FuzzyNumber::AlphaSupportSize(double alpha) const {
  const int lo = AlphaCutLower(alpha);
  const int hi = AlphaCutUpper(alpha);
  return (hi >= lo) ? (hi - lo + 1) : 0;
}

}  // namespace fdy
