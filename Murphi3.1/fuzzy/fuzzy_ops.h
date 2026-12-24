#ifndef FDY_FUZZY_OPS_H
#define FDY_FUZZY_OPS_H

#include "fuzzy_number.h"

#include <vector>

namespace fdy {

struct LeakResult {
  FuzzyNumber updated_key;
  double entropy_before;
  double entropy_after;
  int support_before_alpha05;
  int support_after_alpha05;
  double hartley_drop_bits;
  bool one_bit_leak;
};

FuzzyNumber FuzzyIntersection(const FuzzyNumber &a, const FuzzyNumber &b);
FuzzyNumber FuzzyEncrypt(const FuzzyNumber &key,
                         const FuzzyNumber &msg,
                         const std::vector<double> &alpha_cuts =
                             std::vector<double>{0.2, 0.5, 0.8, 1.0});

double FuzzyEntropy(const FuzzyNumber &value);
LeakResult LeakInformation(const FuzzyNumber &current_key,
                           double observed_value,
                           double noise_sigma);

}  // namespace fdy

extern "C" {

struct FuzzyNumberC {
  int mean_q;
  int sigma_q;
  int domain_min;
  int domain_max;
};

struct LeakResultC {
  FuzzyNumberC updated_key;
  double entropy_before;
  double entropy_after;
  int support_before_alpha05;
  int support_after_alpha05;
  double hartley_drop_bits;
  int one_bit_leak;
};

FuzzyNumberC FDY_FuzzyIntersection(FuzzyNumberC a, FuzzyNumberC b);
FuzzyNumberC FDY_FuzzyEncrypt(FuzzyNumberC key, FuzzyNumberC msg);
double FDY_FuzzyEntropy(FuzzyNumberC value);
LeakResultC FDY_LeakInformation(FuzzyNumberC current_key,
                                double observed_value,
                                double noise_sigma);

}

#endif  // FDY_FUZZY_OPS_H
