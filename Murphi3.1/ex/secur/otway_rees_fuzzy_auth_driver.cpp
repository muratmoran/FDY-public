#include "otway_rees_fuzzy_auth.C"

#include "../../fuzzy/fuzzy_ops.h"

extern "C" void LeakInformation(const mu_1_Real4_2& mu_cur_mean,
                                 const mu_1_Real4_2& mu_cur_sigma,
                                 const mu_1_Real4_2& mu_observed,
                                 const mu_1_Real4_2& mu_noise,
                                 mu_1_Real4_2& mu_out_mean,
                                 mu_1_Real4_2& mu_out_sigma,
                                 mu_0_boolean& mu_one_bit_leak)
{
  const fdy::FuzzyNumber current_key(static_cast<double>(mu_cur_mean),
                                     static_cast<double>(mu_cur_sigma),
                                     0,
                                     255);

  const fdy::LeakResult result =
      fdy::LeakInformation(current_key,
                           static_cast<double>(mu_observed),
                           static_cast<double>(mu_noise));

  mu_out_mean = result.updated_key.mean();
  mu_out_sigma = result.updated_key.sigma();
  mu_one_bit_leak = result.one_bit_leak ? 1 : 0;
}
