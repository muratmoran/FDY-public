#include "fuzzy_ops.h"

#include <cmath>
#include <cstdlib>
#include <iostream>

namespace {

void Require(bool condition, const char *message) {
  if (!condition) {
    std::cerr << "[FAIL] " << message << "\n";
    std::exit(1);
  }
}

}  // namespace

int main() {
  using fdy::FuzzyNumber;

  // State 0: near-total ignorance (very wide Gaussian over key domain 0..255).
  FuzzyNumber key_a(127.5, 120.0, 0, 255);

  // Action 1: high-noise observation around 128.
  fdy::LeakResult leak1 = fdy::LeakInformation(key_a, 128.0, 40.0);

  Require(std::abs(leak1.updated_key.mean() - 128.0) <= 3.0,
          "First leak should center around observed value.");
  Require(leak1.entropy_after < leak1.entropy_before,
          "First leak should reduce entropy.");

  // Action 2: low-noise observation around 129.
  fdy::LeakResult leak2 =
      fdy::LeakInformation(leak1.updated_key, 129.0, 5.0);

  Require(leak2.updated_key.sigma() < leak1.updated_key.sigma(),
          "Second leak should sharpen the posterior distribution.");
  Require(leak2.hartley_drop_bits > 1.0,
          "Second leak should drop alpha=0.5 support by more than one bit.");

  std::cout << "Scenario: Needham-Schroeder fuzzy side-channel update\n";
  std::cout << "Leak1: entropy " << leak1.entropy_before << " -> "
            << leak1.entropy_after << ", support "
            << leak1.support_before_alpha05 << " -> "
            << leak1.support_after_alpha05 << "\n";
  std::cout << "Leak2: entropy " << leak2.entropy_before << " -> "
            << leak2.entropy_after << ", support "
            << leak2.support_before_alpha05 << " -> "
            << leak2.support_after_alpha05 << ", Hartley drop(bits)="
            << leak2.hartley_drop_bits << "\n";

  return 0;
}
