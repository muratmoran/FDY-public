# Fuzzy Dolev-Yao Core (Prototype)

## Files
- `fuzzy_number.h/.cpp`: quantized Gaussian fuzzy number (`mean`, `sigma`), alpha-cuts, membership discretization.
- `fuzzy_ops.h/.cpp`: core operations:
  - `FuzzyIntersection` (product T-norm, Gaussian product update)
  - `FuzzyEncrypt` (extension-principle approximation via alpha-cuts `{0.2,0.5,0.8,1.0}`)
  - `FuzzyEntropy` (normalized discrete Shannon entropy)
  - `LeakInformation` (in-place leak update + Hartley 1-bit leak flag)
- `test_fuzzy.cpp`: acceptance scenario for two staged leaks.

## Build and Test
```bash
g++ -std=c++11 -O2 fuzzy/fuzzy_number.cpp fuzzy/fuzzy_ops.cpp fuzzy/test_fuzzy.cpp -o fuzzy/test_fuzzy
./fuzzy/test_fuzzy
```

### Sweep knobs (compile-time)
- `FDY_MEMBERSHIP_LEVELS` (default `101`): discretization levels on `[0,1]`.
- `FDY_SIGMA_DECIMALS` (default `2`): sigma quantization digits (`real(4,n)`-style backend precision).

Example:
```bash
g++ -std=c++11 -O2 -DFDY_MEMBERSHIP_LEVELS=255 -DFDY_SIGMA_DECIMALS=4 \
  fuzzy/fuzzy_number.cpp fuzzy/fuzzy_ops.cpp fuzzy/test_fuzzy.cpp -o fuzzy/test_fuzzy_255_4
```

## C ABI Wrappers
`fuzzy_ops.h` exposes `extern "C"` wrappers with `FuzzyNumberC` / `LeakResultC`:
- `FuzzyIntersection`
- `FuzzyEncrypt`
- `FuzzyEntropy`
- `LeakInformation`

These wrappers are intended for linking from generated verifier code through external declarations.
