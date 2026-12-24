#include "fuzzy_ops.h"

#include <iomanip>
#include <iostream>
#include <vector>

int main() {
  using fdy::FuzzyNumber;

  const std::vector<double> noise_sweep = {
      1.0, 2.0, 3.0, 4.0, 5.0, 6.0, 8.0, 10.0, 12.0,
      15.0, 20.0, 25.0, 30.0, 35.0, 40.0, 50.0, 60.0};
  const std::vector<double> threshold_bits = {0.5, 1.0, 1.5, 2.0};

  // Same setup as acceptance test and protocol-side leakage policy.
  FuzzyNumber key(127.5, 120.0, 0, 255);
  const fdy::LeakResult leak1 = fdy::LeakInformation(key, 128.0, 40.0);

  std::cout << "noise_sigma,leak1_support,leak2_support,leak2_entropy_after,"
               "hartley_drop_bits,one_bit_policy,th_ge_0_5,th_ge_1_0,th_ge_1_5,th_ge_2_0\n";

  std::cout << std::fixed << std::setprecision(6);
  for (double noise2 : noise_sweep) {
    const fdy::LeakResult leak2 =
        fdy::LeakInformation(leak1.updated_key, 129.0, noise2);

    std::cout << noise2 << ","
              << leak2.support_before_alpha05 << ","
              << leak2.support_after_alpha05 << ","
              << leak2.entropy_after << ","
              << leak2.hartley_drop_bits << ","
              << (leak2.one_bit_leak ? "1" : "0");

    for (double t : threshold_bits) {
      std::cout << "," << ((leak2.hartley_drop_bits >= t) ? "1" : "0");
    }
    std::cout << "\n";
  }

  return 0;
}
