# The spikes of MA A1's planning (2026-12-26)

Run on this workstation with S15 session 2's frozen base, built from the pin move's Commit 1 (`9e83b3fe0d`): the binaries
`.claude/worktrees/s15/build/s15/s2/frozen/base/{cerastes,cerastes-fe}` and the scripts of its `base-wt`. One verifier run
at a time (the owner, question 1804), each in a memory-limited scope (`spikes/run.sh`: 8 GB, `--timeout=150`,
`--keep-vpr`); `spikes/seq.sh` ran a list in sequence. **Both scripts name the scratchpad and that frozen base: copy and
re-point them, never run them as they are.** The logs `spikes/e*.log` are the runs' last lines. Times are of a machine
with two other sessions running (load about 27): compare them with each other, not with a quiet run.

Step 0 of the execution runs each file again on its own base and compares with the "Result" column; a difference is
reported before any code (plan §3).

## 1. What the front end shows (`cerastes-fe.sh --c23|--c++20 --il_display <file>`; no verifier)

| File | What | Result |
|---|---|---|
| `s1.c` | `__builtin_bswap64`, `ctz`, `ffs`, `expect`, `add_overflow(int, int, int *)`, `mul_overflow(short, unsigned long, long long *)`, `ctz(8u)` | each callee is a routine with `builtin_function_kind` set, `compiler_generated`, `declared_type: NULL`; the overflow builtins have type `bool (...)` (`has_ellipsis`) and their arguments keep their own types (`short`, `unsigned long`: no promotion cast); `__builtin_ctz(8u)` is a constant `3` whose `expr` is the call |
| `k1.c`, `k1.cpp` | `__builtin_expect(1, 1)`, `__builtin_expect(!!(sizeof(long) == 8), 1)`, `__builtin_ffs(12)`, `__builtin_add_overflow(1, 2, r)` | the `if` over `__builtin_expect` of constants keeps the call (not folded), in C and C++ |
| `i1.c`, `i1.cpp` | the nine intrinsics, and `_pdep_u64(1ull, 3ull)` | no diagnostic without any `-m` flag; the callees are `_addcarry_u64`, `_subborrow_u64`, `_mulx_u64`, `_lzcnt_u64`, `__tzcnt_u64` (for the macro `_tzcnt_u64`), `_pdep_u64`, `_pext_u64`, `__rdtsc`, `_rdrand64_step`; `_pdep_u64(1ull, 3ull)` keeps its call in both modes. **In C** `_pdep_u64` and `_addcarry_u64` are each one routine, `sc_static`, `is_inline`, `defined`. **In C++** `_pdep_u64` is two routines: one with `defined: FALSE`, `is_ifunc: TRUE` and a `targeted_versions` list, one with `defined: TRUE` and `is_target_specific_version`; `_addcarry_u64` is one routine, `is_constexpr`, `defined` |

## 2. What the verifier says today (`run.sh <file>`)

| File | What | Result | Time |
|---|---|---|---|
| `a1.c` | `return __builtin_ctz(8u);` | `rejected cerastes-unsupported_expression` L5: "a call of "__builtin_ctz" that the compiler evaluated at compile time" | 0.1 s |
| `a2.c` | `ckd_add(r, a, b)` with `<stdckdint.h>` | `rejected cerastes-call_without_contract` L8, naming `__builtin_add_overflow` | 0.1 s |
| `a3.c` | a file that only includes `<immintrin.h>` | verified | 5.0 s |
| `h1.c` | a call of `_addcarry_u64`, no contract | `rejected cerastes-call_without_contract` L6 | 1.4 s |
| `h2.c` | the same with the program's own contract on a `static __inline` redeclaration | verified | 8.2 s |
| `h3.c` | `h2.c` with a wrong postcondition of the caller | `error postcondition` L14 | 9.5 s |
| `h2.cpp` | `h2.c` as C++ | front-end error 172: linkage conflict with the header's declaration (`extern "C"` there) | 0.5 s |
| `h4.cpp` | the redeclaration spelled as the header's (`extern "C" { __inline constexpr ... }`) | verified | 15.5 s |
| `j2.cpp` | a `static __inline__ constexpr` redeclaration of `_pdep_u64` with a contract | `rejected cerastes-unsupported_declaration` L3: "a constexpr function is not supported" | 2.3 s |
| `j__pdep_u64`, `j__mulx_u64`, `j__rdrand64_step`, `j__addcarry_u64`, `j__lzcnt_u64`, `j__tzcnt_u64` (`.c` and `.cpp`) | one call each, no contract | `rejected cerastes-call_without_contract` in both modes (for `_tzcnt_u64` the message names `__tzcnt_u64`) | under 3 s |

## 3. Models of what A1 builds (a stand-in function with the contract, and callers)

| File | What | Result | Time |
|---|---|---|---|
| `b1.c`, `b2.c` | `ctz` at 32 and 64 bits as a `pure` chain definition behind a stand-in, with three callers (the characterization, a constant, "the shifted value is odd") | Silicon did not finish | 150 s each |
| `e1.c` | the 32-bit chain definition and `ctz(8) == 3` | verified | 18.6 s |
| `e2.c` | the 32-bit chain definition and the characterization proved by a caller | verified | 16.0 s |
| `e3.c` | the characterization as the `pure` function's own `ensures`, with "the shifted value is odd" | Silicon did not finish | 150 s |
| `e4.c` | **the characterization as the stand-in's contract**, with "the shifted value is odd" and the constant | verified | 8.9 s |
| `c64.c` | `e4.c` at 64 bits | verified | 11.7 s |
| `w64.c` | the 64-bit witness: a chain body proved against the contract | verified | 45.2 s |
| `ffs.c` | a first `ffs` contract with an unsigned mask over a signed argument | `error conversion` L3 (a fault of the spike's text: the contract is checked too) | 12.7 s |
| `ffs2.c` | `ffs` over the two's complement pattern; OpenSSL's `idx = __builtin_ffs(n) - 1` in `0..31`; `ffs(12) == 3` | verified | 10.8 s |
| `m_clz.c` | `clz` by its bracket; the bit length; `clz(1) == 63` | verified | 7.1 s |
| `m_bswap.c` | `bswap64` as a sum of bytes; a constant; the low byte to the top | verified | 12.1 s |
| `m_pop.c` | `popcount64` as the 64-term bit sum; `popcount(255) == 8`; zero | verified | 37.2 s |
| `p_range.c` | that contract, a caller that uses the range only | verified | 23.0 s |
| `p_zero.c` | that contract, `x == 0` gives 0 | verified | 25.3 s |
| `p_bit.c` | that contract, `popcount(1ull << k) == 1` | Silicon did not finish | 150 s |
| `o1.c` | `__builtin_add_overflow` on `int` and OpenSSL's `safe_add_int` as written | verified | 9.4 s |
| `o2.c` | `__builtin_mul_overflow` on `int64_t` (a 128-bit product) and `safe_mul_int64` as written (`(a < 0) ^ (b < 0)`) | verified | 15.5 s |
| `o3.c` | `__builtin_mul_overflow` on `size_t` and `safe_mul_size_t` as written (`return a * b;`) | `error overflow` L26: cerastes does not wrap (record 0022) | 7.9 s |
| `o3b.c` | the same with `return r;` | verified | 9.6 s |
| `o4.c` | the in-line shape `fits ? (*res = v1, false) : (*res = v2, true)`; the target also an operand | verified | 9.1 s |
| `m_store.c` | `_mulx_u64` and `_addcarry_u64` as store-then-value shapes; a two-limb addition | verified | 8.4 s |

The lint of the base (`CERASTES_JOBS=1 python3 scripts/lint_viper.py <file>.vpr`) is clean on the Viper of `o4`, `c64`, `o1`
and `ffs2`.

## 4. The CPU (`g++-16 -std=c++26 -fcontracts -Wall -Wextra -Werror -DCERASTES_RUN_CONTRACTS=2 -O0|-O2 -I include`)

| File | What | Result |
|---|---|---|
| `run1.cpp` | wrappers around `__builtin_ctz` and `__builtin_add_overflow` under their contracts, a `main` over eight and thirty-six inputs | exit 0 at `-O0` and `-O2` |
| `run1_wrong.cpp` | the `ctz` wrapper claiming `r <= 30` | "contract violation in function int ctz_spec(unsigned int) ... CERASTES_ENSURES", `post`, exit 134, at both levels |

`run1.cpp`'s `main` loops over local arrays; it was compiled and run, never verified. The plan's generated wrappers use
straight-line calls on constants instead (the second cold read's finding 9).

## 5. Not measured

The bit-count witness of `popcount` and `parity` (plan §3, table T-W); a view with a `MustInit` out-parameter built in VIR
(T-V); the self-test attaching a body to such a function (T-W); the C++ multiversion fields from the encoder (T-X);
anything on macOS.
