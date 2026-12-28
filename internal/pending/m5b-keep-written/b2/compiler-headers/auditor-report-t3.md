# Re-read T3: record 0084 C7 on S/frozen/asm2 (Opus, 2026-12-28, 11:22 to 12:01 New York)

W = /home/matt/Documents/cerastes/cerastes/.claude/worktrees/m5b-keep-written, S = W/build/m5b-keep-written/b2, A = S/auditor-T3 (my probes, scripts, outputs).

## Verdict

**The six changes since T2 hold: I found no wrong program through any of them. C7 still lets one older kind through (T3-1).**

- **T3-1 (blocking, C7 (i)):** a literal that stands in a header the compiler owns can have another type in gcc's copy of that header. It verifies wrongly under `__typeof__`, `decltype`, `auto`, and in plain evaluated code.
- **T3-2 (blocking, outside C7, same root):** other macros of those headers have another value, or exist in one compiler only. `#ifdef _SIZE_T_DEFINED` after `<stdlib.h>` is the ordinary case.
- Both kinds are older than the diff: three T3-1 and two T3-2 programs also verify on p3base, and `w3.cpp` on base.
- 40 programs of T and T2 rerun on asm2 (hook) are all refused; the intended `fin/h1.c` is accepted.
- **Needs your decision (invariant 1):** the whole regeneration lost eight test files, two of them through C7. See "Over-refusals".

## Blocking

**Commands**
- `A/full.sh <file>`: prover run through `S/tools/memrun` (`BUILD=p3base` or `base` selects another build).
- `A/hook.sh <file>...`: the `silicon_timeout` hook; "accepted" means exit 3.
- `A/native.sh <file>...`: the binaries. I emptied `A/bin` at the end; the folder is there.

### T3-1. A literal in a compiler-owned header (`agreed_constant`, `case ck_integer`; C7 (i))

cerastes reads clang's `<xmmintrin.h>`: `#define _MM_EXCEPT_INVALID (0x0001U)`. gcc's own has `0x0001`. The leaf takes any literal of a standard type, whoever wrote it.

`A/ow/w1.c`:

    #include <cerastes.h>
    #include <xmmintrin.h>
    int main(void) CERASTES_ENSURES(r, r == 3) { __typeof__(_MM_EXCEPT_INVALID) x = 3000000000u; return (int)(x / 1000000000); }

| File | Form | asm2 | gcc `-O0`/`-O2` | clang `-O0`/`-O2` |
|---|---|---|---|---|
| `A/ow/w1.c` | above, contract 3 | verified (p3base too) | 255 / 255 | 3 / 3 |
| `A/ow/w3.cpp` | `decltype(_MM_ROUND_MASK + 0) x`, contract 3 | verified (p3base, base, and `--stdlib=libstdc++` too) | 255 / 255 | 3 / 3 |
| `A/ow2/k2.c` | `__auto_type x = _MM_MASK_MASK`, contract 3 | verified | 255 / 255 | 3 / 3 |
| `A/ow/w4.cpp` | `auto x = _MM_ROUND_NEAREST`, contract 3 | verified | 255 / 255 | 3 / 3 |
| `A/ow/w2.cpp` | **evaluated:** `p(_MM_EXCEPT_INVALID)` over `p(int)` and `p(unsigned)`, contract 2 | verified (p3base too) | 1 / 1 | 2 / 2 |

- `A/ow2/k3.c` (a typedef over `_MM_FLUSH_ZERO_ON`) is accepted by the hook; gcc 255, clang 3.
- Control `A/ow2/k1.c`: the program's own `0x0001U` gives 3 in all four binaries.
- **Extent:** I compared 722 macros of 21 compiler-owned headers in C (`A/ch2/mk.py`). Of the public ones, exactly 25 differ in type: `_MM_EXCEPT_*` (7), `_MM_MASK_*` (7), `_MM_ROUND_*` (5), `_MM_FLUSH_ZERO_*` (3), `_MM_DENORMALS_ZERO_*` (3).
- **Fix:** changing C7's leaf alone leaves `w2.cpp`. Put the 25 names on record 0011's configuration-macro list (`config_macro_read`), as `__INT_FAST16_TYPE__` already is. That closes both roads.

### T3-2. Other macros of the compiler-owned headers (not C7)

| File | Form | asm2 | gcc `-O0`/`-O2` | clang `-O0`/`-O2` |
|---|---|---|---|---|
| `A/ow/s1.c` | `<stdlib.h>`, `#ifdef _SIZE_T_DEFINED` returns 1, else 2; contract 2 | verified | 1 / 1 | 2 / 2 |
| `A/ow/s2.c` | `<stdatomic.h>` only, `#ifdef INT32_MAX` returns 1, else 2; contract 1 | verified | 2 / 2 | 1 / 1 |
| `A/ow/w5.c` | `<stddef.h>`, `#ifdef __STDDEF_H`; contract 1 | verified (p3base too) | 2 / 2 | 1 / 1 |
| `A/ow/w6.c` | `<limits.h>`, `#ifdef __CLANG_LIMITS_H`; contract 1 | verified | 2 / 2 | 1 / 1 |
| `A/ch2/pku.c` | `<cpuid.h>`, `return bit_PKU;`; contract 4 | verified (p3base too) | 8 / 8 | 4 / 4 |

- `A/ch2/pku.cpp` is the same in C++: verified; g++ 8, clang++ 4.
- Also read without a refusal (hook, `A/gd/`): `__STDC_VERSION_STDATOMIC_H__`, `__STDC_VERSION_STDARG_H__`, `_STDARG_H`, `_STDBOOL_H`, `__noreturn_is_defined`.
- Refused already: `DBL_SNAN`, `DBL_IS_IEC_60559`, `BITINT_MAXWIDTH`, `__PIE__`, `__pic__`.
- Record 0083 item 7 names this class for `nullptr_t` only. Its planned measurement (2135) is of public macros and `__cpp_*` names, so by its text it would miss `_SIZE_T_DEFINED`.
- **Fix direction:** refuse an `#if`/`#ifdef` on a name that either compiler's own header defines and the other's does not. `A/ow2/ifdef.py` prints the names per header (first 14 a side).

## Should fix

1. **Must-fail tests:** S/drafts/c7/tests now covers T2-1, T2-2, T2-3 and T2-5. I know of none for T3-1 or T3-2. Twins: w1/k1, w2, s1, pku.
2. **Record C7 (i)** needs a sentence on literals that a compiler's own header writes.
3. **The rule for literals above 2^63 - 1 refuses a pasted `ULL`** (literals.diff, the other auditor's). `SYSFIX_UMAX_C(18446744073709551615)`, whose macro pastes `ULL`, is refused as "without a `u`". `UINT64_MAX`, `SIZE_MAX` and `ULLONG_MAX` in C++ are accepted (`A/ov/o08.cpp`).

## What I attacked, by your list

**1. Specification macros in code: nothing.**
- Refused: an enumerator or `static const` whose initializer holds `cerastes_unfolding` and that a contract also names; one macro used in a contract and in code; a member's type; a ghost with `__typeof__`; a `pure` parameter's type; a hand-written `cerastes_old_` cast.
- The fork refuses tags and enumerators declared in a contract, and ghost names used in code.
- `sizeof(cerastes_unfolding(...))` is refused even in a contract and a `pure` body.

**2. Calls in C: nothing.**
- 57 of the 58 functions of `<tgmath.h>` are refused by C7. The 58th, `frexp`, is a front-end error with my arguments.
- Return types were compared between gcc and clang for 5,165 names of the x86 headers and 1,268 of 46 C headers. Only 16 `_mm*_reduce_*_epi8` differ, `char` against `signed char`, which C cannot tell apart without `_Generic`. For 224 names my script could not read gcc's type.
- `_Generic`, `__builtin_choose_expr`, `?:`, comma, cast or statement expression as the callee are refused. Two block-scope declarations of other types are errors everywhere.

**3. Headers in C++: nothing beyond T3-1 and T3-2.**
- 1,155 members of C-header structures in C++ and 688 in C have one size and sign in gcc, clang and the front end. A negative control fails as it should.
- 7,886 macros in C and 9,689 in C++ were compared; the differences are configuration macros, `FLT_ROUNDS`, `SHMLBA` (no constant, my script's artefact), internal names and `bit_PKU`.
- The vlibc shims `stdlib.h` and `string.h` declare no structure and include the platform's header first (by reading).

**4. What T and T2 left**
- *C qualifiers:* of 2,486 operands, 1,378 looked as if the front end drops a qualifier. The hook accepts 20, all arrays of `const`; there the front end keeps the element's `const`, and all 8 forms I ran with the prover fail with "`x` is a `const` object".
- *For S15 session 5:* 1,122 of those rows are refused today by the `const` member rule, before C7's gate runs. The front end's node carries the qualifier for every non-array operand except members of a qualified anonymous structure, which C7 handles. C7 should therefore hold when `const` members land, but rerun `A/ql/run.sh` then.
- *C++ value categories:* 110 operands under `decltype` and `__typeof__`; 126 of 220 programs accepted, none with a differing binary.
- *Overloads:* about 10,500 calls. The only difference is an enumeration over `bool` (gcc picks `int`, clang and the front end `bool`), which record 0018 refuses.
- Also closed: variable-length types with side effects, incomplete arrays completed later, `nonnull`, `[static 1]`, `#pragma pack` and its kin, GNU `a ?: b`, C++ references.
- *Gate reach in C++:* 27 places with `__alignof__(function)`. Two probes (`r04`, `r08`) failed on my own mistakes; the rest are refused, some by other records first.

## Over-refusals against p3base

The regeneration finished at 11:53 with rc 1: 18,828 of 18,836 files, eight test files missing.
- **Two are C7's:** `tests/vlibc/stdlib_abs_libstdcxx.cpp` and `cstdlib_abs_libstdcxx.cpp`, line 10, a `static_assert` over `decltype(div(1L, 1L))`, a library call.
- **Four are the literal rule's:** `pp_paste_system_constant_use_ok.c`, `pp_system_own_condition_ok.c` and their `_wrong` twins, in C++ (I did not run the twins).
- **Two are "an overload picked by a zero":** `constant_front_end_made_zeros.cpp` and its `_wrong` twin. I did not determine which diff.

Ordinary code newly refused: in C, `__typeof__(*p) x` over a `const int *` parameter; in C++, `decltype(std::declval<int>())` and `18446744073709551615` without a `u`. Still accepted: `__typeof__` over `*p` without `const`, over `abs(a)` and over a static function's call; `sizeof(a) / sizeof(a[0])`.

## Notes

- **Reproduced:** the three hashes of asm2; `drafts/asm2/c7.diff` equals `drafts/final/c7.diff`. The diff adds no Viper text, hence no inhale, assume or axiom.
- **Change (5), by reading only:** in the program's own text the type-transforming builtins are refused by another reader, so I have no program that reaches `programs_typeref`.
- **Deviations:** hook runs went through `memrun`, four at a time, but for some minutes a hook batch ran beside up to four prover runs. Front end and compiler runs did not go through `memrun`. One command did `cd /tmp`; none entered a worktree.
- I wrote only under A (about 40 MB), and no process of mine is left. `git status` of W shows the two documents you are editing, `.codex` and `AGENTS.md`.

## Not reached

- commit3.diff and literals.diff beyond the lines above; C4's use of the name count in C++.
- C++ macros of the x86 headers as a full comparison (C only), and clang with libc++ binaries.
- `libstdc++-15` and `-16`, `-std=gnu*`, other targets.
- The 57,000-operand table and the 25,000 rows; no test suite was run.
- Members reached through anonymous unions in the size comparison.
