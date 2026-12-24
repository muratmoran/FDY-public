# Fuzzy Dolev-Yao Murphi Project: End-to-End Guide

## 1. What This Project Is
This project extends Murphi with fuzzy-logic support and applies it to a Needham-Schroeder-style authentication model.

In short:
- Murphi was patched so models can use a finite `real(m,n)` type and call external C/C++ functions.
- A fuzzy core library was implemented in C++ (Gaussian fuzzy numbers, intersection, encryption approximation, entropy, leak update).
- A protocol reduction script was added (exact reducts from dependency CSV).
- Security protocol models were added and tested in two modes:
  - `safe` baseline (no side-channel leak): verification passes.
  - `leaky` side-channel model: authentication invariant is violated (expected attack path).

---

## 2. Languages and Tools Used
- **Murphi language** (`.m`) for protocol models.
- **C++11** for generated verifier code, Murphi runtime/compiler patches, and fuzzy logic core.
- **Python 3** for the exact concept-lattice reduct script.
- **Build tooling**:
  - `make` for Murphi compiler in `src/`
  - `g++`/`clang++` for verifier binaries
  - shell scripts (`.sh`) for repeatable build/run

---

## 3. Repository Map (Important Files)

### 3.1 Murphi compiler/runtime extensions
- `src/mu.y`: parser updates (`real`, `extern procedure/function`)
- `src/decl.h`, `src/decl.C`: type system and declaration updates
- `include/mu_util.h`: runtime `mu__real`
- `src/cpp_code.C`: external prototype emission (`extern "C"`)
- `src/symtab.C`: external symbol handling
- `src/parse.C`: int/real type compatibility tweak
- `src/y.tab.c`, `src/y.tab.h`: generated parser artifacts

### 3.2 Fuzzy core
- `fuzzy/fuzzy_number.h`
- `fuzzy/fuzzy_number.cpp`
- `fuzzy/fuzzy_ops.h`
- `fuzzy/fuzzy_ops.cpp`
- `fuzzy/test_fuzzy.cpp`
- `fuzzy/README.md`

### 3.3 Reduction tool
- `tools/reduct_concept_lattice.py`
- `tools/sample_dependency.csv`

### 3.4 Protocol models and build scripts
- Simple fuzzy snippet:
  - `ex/secur/ns_fuzzy_snippet.m`
  - `ex/secur/ns_fuzzy_driver.cpp`
  - `ex/secur/build_ns_fuzzy.sh`
- Larger NS auth (leaky):
  - `ex/secur/ns_fuzzy_auth.m`
  - `ex/secur/ns_fuzzy_auth_driver.cpp`
  - `ex/secur/build_ns_fuzzy_auth.sh`
- Larger NS auth (safe baseline):
  - `ex/secur/ns_fuzzy_auth_safe.m`
  - `ex/secur/ns_fuzzy_auth_safe_driver.cpp`
  - `ex/secur/build_ns_fuzzy_auth_safe.sh`

---

## 4. How It Works (Architecture)

### 4.1 Murphi side
Murphi model files declare protocol state and transitions. The patched compiler now supports:
- `real(m,n)` finite real values in state vectors.
- `Extern Procedure` / `Extern Function` declarations.

This allows model transitions to call external fuzzy logic during state generation.

### 4.2 External fuzzy logic side
C++ fuzzy functions implement side-channel semantics:
- `FuzzyNumber`: Gaussian by `(mean, sigma)` with discretization.
- `FuzzyIntersection`: combines prior + leak (narrowing uncertainty).
- `FuzzyEncrypt`: alpha-cut extension-principle approximation.
- `FuzzyEntropy`: discrete normalized Shannon entropy.
- `LeakInformation`: in-place update and one-bit leak flag from support shrink.

### 4.3 Protocol integration
In leaky model (`ns_fuzzy_auth.m`):
- Two leak transitions run (coarse then fine).
- Leak state (`leakPhase`) gates intruder capability escalation.
- Once fine leak is done, intruder can exploit newly gained knowledge path.
- Authentication invariants are checked during verification.

---

## 5. Build and Run Commands
Assume project root:

```bash
cd /path/to/FDY
```

### 5.1 Build Murphi compiler (if needed)
```bash
cd Murphi3.1/src
make clean
make -j4
```

### 5.2 Run fuzzy core acceptance test
```bash
cd /path/to/FDY/Murphi3.1/fuzzy
./test_fuzzy
```

Expected behavior: two leaks reduce entropy/support; second leak shows >1 bit Hartley drop.

### 5.3 Run reduct script on sample CSV
```bash
cd /path/to/FDY/Murphi3.1/tools
python3 reduct_concept_lattice.py --input sample_dependency.csv
```

Expected output: JSON with reducts/core/redundant vars.

### 5.4 Build + run simple snippet
```bash
cd /path/to/FDY/Murphi3.1/ex/secur
./build_ns_fuzzy.sh
./ns_fuzzy_verifier -ndl -pr
```

### 5.5 Build + run larger NS baseline (`safe`)
```bash
cd /path/to/FDY/Murphi3.1/ex/secur
./build_ns_fuzzy_auth_safe.sh
./ns_fuzzy_auth_safe_verifier -ndl -pr
```

Expected: `No error found`.

### 5.6 Build + run larger NS with side-channel (`leaky`)
```bash
cd /path/to/FDY/Murphi3.1/ex/secur
./build_ns_fuzzy_auth.sh
./ns_fuzzy_auth_verifier -ndl -pr
```

Expected: invariant failure (`responder correctly authenticated`) showing attack path.

---

## 6. Interpreting Results

### 6.1 Baseline safe model
- Status should be `No error found`.
- This is your control run with no side-channel capability upgrade.

### 6.2 Leaky model
- Expected failure:
  - `Invariant "responder correctly authenticated" failed`
- This indicates a protocol-authentication break became reachable under side-channel-enabled intruder behavior.

### 6.3 Useful run modes
- Verification BFS:
  - `./<verifier> -ndl -pr`
- Verbose simulation trace:
  - `./<verifier> -s -p -tf`

---

## 7. What We Demonstrated
1. Murphi can store finite fuzzy state components through `real(4,2)`.
2. Murphi rules can call external C++ fuzzy operations.
3. Side-channel leak accumulation can be modeled as state transitions.
4. The same protocol can be checked in both no-leak and leak-enabled modes.
5. Leak-enabled mode exposes an authentication violation that does not appear in baseline mode.

---

## 8. Known Caveats / Limitations
- **Legacy compiler warnings** are expected (old Murphi code + modern clang/g++). They are noisy but non-blocking.
- In this current patched build, legacy `scalarset/multiset` examples (like original `ns.m`) are not currently usable as-is; the larger auth models here are written with explicit finite ranges and single-slot message state for compatibility.
- State-space counts can vary slightly between runs/options.

---

## 9. Troubleshooting

### 9.1 “Permission denied” on scripts
```bash
chmod +x \
  Murphi3.1/ex/secur/build_ns_fuzzy.sh \
  Murphi3.1/ex/secur/build_ns_fuzzy_auth.sh \
  Murphi3.1/ex/secur/build_ns_fuzzy_auth_safe.sh \
  Murphi3.1/tools/reduct_concept_lattice.py
```

### 9.2 Running wrong binary/path
Use absolute or full relative path from project root, for example:
```bash
cd /path/to/FDY/Murphi3.1/ex/secur
./ns_fuzzy_auth_verifier -ndl -pr
```

### 9.3 “Run this program with -h” keeps appearing
That line is part of Murphi startup banner and appears in normal runs too. It is not an error by itself.

---

## 10. Quick Reproduction Script (Manual)

```bash
cd /path/to/FDY/Murphi3.1/ex/secur

# baseline
./build_ns_fuzzy_auth_safe.sh
./ns_fuzzy_auth_safe_verifier -ndl -pr

# side-channel
./build_ns_fuzzy_auth.sh
./ns_fuzzy_auth_verifier -ndl -pr
```

Expected high-level outcome:
- baseline: pass
- side-channel: authentication invariant violation

---

## 11. Next Practical Steps
- Add one-model toggle (compile-time constant) to switch safe/leaky behavior without separate files.
- Export and archive attack traces automatically in CI-style scripts.
- Calibrate leak schedule/noise and alpha-cuts against target experiment settings.
- Expand agent/message domains to stress-test state explosion and reduction effectiveness.
