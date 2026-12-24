#ifndef FDY_FUZZY_NUMBER_H
#define FDY_FUZZY_NUMBER_H

#include <cmath>

#ifndef FDY_MEMBERSHIP_LEVELS
#define FDY_MEMBERSHIP_LEVELS 101
#endif

#ifndef FDY_SIGMA_DECIMALS
#define FDY_SIGMA_DECIMALS 2
#endif

namespace fdy {

class FuzzyNumber {
public:
  static const int kDefaultDomainMin = 0;
  static const int kDefaultDomainMax = 255;
  static const int kMembershipLevels = FDY_MEMBERSHIP_LEVELS;

  FuzzyNumber();
  FuzzyNumber(double mean,
              double sigma,
              int domain_min = kDefaultDomainMin,
              int domain_max = kDefaultDomainMax);

  static int QuantizeMean(double mean, int domain_min, int domain_max);
  static int QuantizeSigma(double sigma);
  static double DequantizeSigma(int sigma_q);

  double mean() const { return static_cast<double>(mean_q_); }
  int mean_q() const { return mean_q_; }
  int sigma_q() const { return sigma_q_; }
  double sigma() const { return DequantizeSigma(sigma_q_); }
  int domain_min() const { return domain_min_; }
  int domain_max() const { return domain_max_; }

  double Membership(int x) const;
  int MembershipLevel(int x) const;

  // Interval where mu(x) >= alpha.
  int AlphaCutLower(double alpha) const;
  int AlphaCutUpper(double alpha) const;
  int AlphaSupportSize(double alpha) const;

private:
  int mean_q_;
  int sigma_q_;  // fixed-point sigma, scale=100
  int domain_min_;
  int domain_max_;
};

}  // namespace fdy

#endif  // FDY_FUZZY_NUMBER_H
