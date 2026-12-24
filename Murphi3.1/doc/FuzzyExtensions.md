# Murphi Fuzzy Extensions

This tree includes compiler/runtime extensions for fuzzy protocol modeling.

## 1. New type: `real(m,n)`
`real(m,n)` is a finite precision numeric type.
- `m`: mantissa digits
- `n`: exponent digits
- Example: `real(4,2)`

Implementation notes:
- Mapped to runtime class `mu__real` (in `include/mu_util.h`).
- Stored as an encoded finite state in the Murphi state vector.
- Supports assignment from `int` and `double` in generated C++.

## 2. External declarations
Two new forms are supported:

```murphi
Extern Procedure Foo(a: T; Var b: U);
Extern Function Bar(x: T): U;
```

Generated verifier code emits C-linkage prototypes:

```cpp
extern "C" void Foo(...);
extern "C" U Bar(...);
```

This allows linking external fuzzy logic implementations.

## 3. Example snippet
See `ex/secur/ns_fuzzy_snippet.m`.

Compile snippet with:

```bash
cd src
./mu ../ex/secur/ns_fuzzy_snippet.m
```
