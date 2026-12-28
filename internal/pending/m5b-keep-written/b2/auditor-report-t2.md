# Re-read T2: record 0084 C7 on S/frozen/dev9 (Opus, 2026-12-28, 10:25 to 10:53 New York)

W = /home/matt/Documents/cerastes/cerastes/.claude/worktrees/m5b-keep-written, S = W/build/m5b-keep-written/b2, A = S/auditor-T2 (my probes, scripts, outputs `out-*.txt`, `full-*.txt`).

## Verdict

**Not sound as built: five kinds of wrong program still verify on S/frozen/dev9.** Each is confirmed by a real prover run ("verified", exit 0) and by gcc 16 and clang 21 binaries at `-O0` and `-O2`.

- **T2-1, T2-2:** B1's narrowed pass, forged in two ways.
- **T2-3:** `cerastes_unfolding` under `__typeof__` in program code (C7 (viii)).
- **T2-4:** a decimal literal above `LLONG_MAX` in C++ (C7 (i)). The same literal also gives a wrong verification in *evaluated* code, outside C7.
- **T2-5:** a C call that picks an overload, `<tgmath.h>` (C7 (vi)). It lets question 2026's own operand through.

One program of each kind also verifies on S/frozen/base, so none is new with the diff. Audit T's four findings are closed: the 14 of its programs that I reran on dev9 are all refused, exit 2. In 1,611 test and doc files that use these forms, no file accepted by base is refused by dev9.

## Blocking

**Commands**
- `A/full.sh <file>` is the prover run through `S/tools/memrun`; `BUILD=base` selects the base.
- `A/hook.sh <file>...` is the `silicon_timeout` hook; "accepted" means exit 3.
- `A/native.sh <file>...` builds and runs the binaries. I deleted `A/bin`, so `mkdir A/bin` first.

"Diff line" is a line of S/drafts/c7-reread-t2.diff.

### T2-1. `__typeof__(cerastes_old(e))` in program code (`pass_specification_typeof`, diff lines 910 to 954)

The pass asks what the cast looks like, not where it stands. Under a program's own `__typeof__`, the public macro's inner typeref passes, and the outer operand already has the type without `const`.

`A/a/e04.c`:

    #include <cerastes.h>
    const int *gp;
    void set(int *p) CERASTES_REQUIRES(cerastes_owns(*p)) CERASTES_ENSURES(cerastes_owns(*p) && *p == 6) { *p = 6; }
    int main(void)
        CERASTES_ENSURES(r, r == 6)
    {
      __typeof__(cerastes_old(*gp)) x = 5;
      set((int *)&x);
      return x;
    }

| File | Form | dev9 | gcc `-O0`/`-O2` | clang `-O0`/`-O2` |
|---|---|---|---|---|
| `A/a/e04.c` | above, contract 6 | verified | 6 / 5 | 5 / 5 |
| `A/a/e01.c` | `typedef __typeof__(cerastes_old(*gp)) T; T gx = 5;`, contract 6 | verified (base too) | 139 / 139 | 139 / 5 |
| `A/n/q08.c` | `typedef __typeof__(cerastes_old(gp->v)) T;`, contract 6 | verified (base too) | 6 / 5 | 5 / 5 |

- Control `A/a/f00.c` (`__typeof__(*gp) x`): refused.
- Accepted by the hook with differing binaries: `A/r/r1.c` to `r4.c`, `r7.c`, `r8.c` (nested, parenthesised, `gp[0]`, `&cerastes_old(...)`).
- `cerastes_old_value` and `cerastes_whole` in the same place are refused (`e02.c`, `e03.c`).

### T2-2. The written-position test is forged by one macro (`same_written_text`, diff lines 905 to 909)

The cast's type may be a program's typedef, because `skip_typerefs(e->type)` at diff line 915 looks through it. Two uses of one macro's text have one written position.

- `A/a/f01.c`: `#define FN(e) typedef __typeof__(e) *TP; int same(void) ... CERASTES_ENSURES(r, ... r == *(TP)cerastes_old_(&(e))) {...}`, then `FN(*gp)`, then `__typeof__(*(TP)0) x = 5;`
- `A/a/f02.c`: the same with `#define E *gp` used twice and no function-like macro.
- Both: verified on dev9 and base, contract 6. Binaries: gcc 6 / 5, clang 5 / 5.

**Fix for T2-1 and T2-2.** Pass the typeref only when both hold:
1. The cast stands in an annotation or a `pure` body, and not inside the operand of another typeref.
2. `e->type` is itself the unnamed pointer type (no typeref), so nothing else can name the `__typeof__` below it.

`A/fin/h1.c`, one macro with the anonymous cast in a contract, stays acceptable.

### T2-3. `cerastes_unfolding(P, e)` under `__typeof__` in program code (`eok_comma`, diff lines 483 to 491)

The front end reads `(cerastes_unfolding_(P), (e))`; every compiler reads `(e)` (cerastes.h 171 to 175). In C the comma drops qualifiers and decays arrays.

`A/u/u02.c`:

    #include <cerastes.h>
    int f(int *a) CERASTES_ENSURES(r, r == 8) { int g[3] = {1, 2, 3}; return (int)sizeof(__typeof__(cerastes_unfolding(1, g))); }
    int main(void) CERASTES_ENSURES(r, r == 8) { int y = 0; return f(&y); }

- `u02.c`: verified on dev9 and base; all four binaries return 12.
- `A/u/u01.c` (`__typeof__(cerastes_unfolding(1, *gp)) x = 5;`, contract 6): verified on dev9 and base; gcc 6 / 5, clang 5 / 5. `A/u/u05.c` (a typedef over a plain `const int k`): verified on dev9, same binaries.
- Directly under `sizeof` it is refused, `spec_call_in_code` (`u03.c`).

**Root of T2-1 and T2-3.** `check_all_spec_references` (S/dev/src/backend/annotation_checks.cpp 4395 to 4407, 4425) reports a specification function in a type in code only for the four sequence routines and `pure`/predicate functions. The comment there says that this is on purpose. Extending it to `cerastes_old_`, `cerastes_old_value_`, `cerastes_whole_` and `cerastes_unfolding_` outside annotations and `pure` bodies closes both. My text search found no test that has one of them directly under `typeof` in code. doc/modules/ROOT/pages/ordinary-compilers.adoc:309 mentions `sizeof(__typeof__(cerastes_old(e)))`, for contracts that run.

### T2-4. A decimal literal above `LLONG_MAX`, C++ (`agreed_constant`, diff lines 262 to 268)

The type is `__int128` for g++, and an unsigned 64-bit type for clang and the front end. The front end gives no message in C++; in C it is error #23.

`A/n/b1.cpp`:

    #include <cerastes.h>
    int f() CERASTES_ENSURES(r, r == 8) { return (int)sizeof(9223372036854775808); }
    int main() CERASTES_ENSURES(r, r == 8) { return f(); }

| File | Form | dev9 | g++ `-O0`/`-O2` | clang++ `-O0`/`-O2` |
|---|---|---|---|---|
| `b1.cpp` | above, contract 8 | verified (base too) | 16 / 16 | 8 / 8 |
| `b2.cpp` | `decltype(18446744073709551615) x`, contract 8 | verified (base too) | 16 / 16 | 8 / 8 |
| `b4.cpp` | `auto x = 9223372036854775808;`, contract 8 | verified | 16 / 16 | 8 / 8 |
| `v6.cpp` | `a[sizeof(9223372036854775808)] = 2; return a[8];`, contract 2 | verified | 0 / 0 | 2 / 2 |
| `v4.cpp` | **evaluated:** `return ~9223372036854775808 < 1 ? 1 : 2;`, contract 2 | verified (base too) | 1 / 1 | 2 / 2 |

- The suffixes `L` and `LL` do the same (`A/k/k01.cpp`, `k02.cpp`, hook). `u`, hexadecimal and octal agree.
- Comparing it with a negative number or negating it fails closed (`v1.cpp`, `v2.cpp`, exit 1).
- **`v4.cpp` is outside C7:** fixing the C7 leaf alone leaves it. Refuse the literal wherever C++ code writes it. Record 0011 rule (d) already does so in `#if`.

### T2-5. A C call that picks an overload (`agreed_call`, diff lines 684 to 687)

"In C any, and its arguments are not asked" assumes one function per name. Clang's `<tgmath.h>`, which cerastes reads, is built from `__attribute__((overloadable))` functions, so the argument picks the type.

`A/z/y5.c`:

    #include <cerastes.h>
    #include <tgmath.h>
    int f(int a, int *p) CERASTES_ENSURES(r, r == 4) { return (int)(sizeof(__typeof__(sqrt(_Generic((1 ? (void *)(0 && a) : p), int *: 1.0f, default: 1.0L))))); }
    int main(void) CERASTES_ENSURES(r, r == 4) { int x = 0; return f(0, &x); }

- Verified on dev9 and base; all four binaries return 16. `A/z/y4.c` (the null spelled `(void *)((void)0, 0)`) is the same.
- Control `A/z/y0.c` (the same operand without `sqrt`): refused.
- **Fix:** in C, ask the arguments when the callee is overloadable, or refuse a callee with that attribute. A program's own `overloadable` is refused already (`A/w/w04.c`).

## Should fix

1. **`std::make_signed_t<std::streamoff>` comes through C7's road** (the pass behind a system name, diff lines 814 to 821 and 861 to 867). `streamoff` is `long long` in libc++ and `long` in libstdc++. `A/lf/l02f.cpp` picks an overload by it: verified with 4 on dev9 and base; all four binaries return 3.
   - Without C7's road, the same kind as question 1617: `std::streamoff x` (`l01f.cpp`, verified 4, binaries 3) and `std::ios_base::openmode(0)` (`l28f.cpp`, verified 2, binaries 1). 1617's text speaks of types with another *size*; these have the same size and another type.
2. **Record text of C7.** (i) needs the literal exception, (vi) the overload exception, (viii) "in an annotation or a `pure` body only". The sentence on `cerastes_old` ("known by its operand, which is the very argument of that call") is not enough, by T2-1 and T2-2.
3. **Must-fail tests.** A text search of S/drafts/c7/tests finds none for T2-3, T2-4 or T2-5. For T2-1 and T2-2 there is one hit, `reject_typeof_const_typedef.c:42`, which I did not read. Twins: e04/f00, f01, u02/u03, b1 and v4, y5/y0.

## Notes

**Checked, no difference found**
- *B1 in reverse:* `cerastes_old` over `*p`, `p->a[i]`, `a[n - 1]`, `const` places and `*p->q` is accepted, also through the program's own wrapper macros. It is refused over an element in a loop invariant, on base too.
- *B2:* 801 statement expressions under `sizeof` (21 declared types, 38 last expressions) have one size in all three. A `typedef`, a label, an `if`, a nested block with a deduced local and `__builtin_choose_expr` in a declaration are refused.
- *B3, B4:* sizes and alignments of 126 C and 74 C++ types agree wherever both compilers accept the type, including empty and flexible structures, unions, member pointers, references, `max_align_t`, `long double`, `[[no_unique_address]]` and virtual bases. Only g++ accepts `sizeof` of `void` or a function type in C++; C7 refuses both.
- *Enumerations:* size and sign of about 3,490 C operands over 14 enumerations agree.
- *C++ `__typeof__` and `decltype`:* 220 operands, `const` included, agree. `const` survives there (`A/n/q02.cpp` fails with a permission error, as it should).
- *Type operands in C:* `typeof_unqual(T)` and arrays of `const` behave as in both compilers.
- *Function pointers:* a pointer to a `noreturn` function and a function with `[[const]]` are refused by other records. `decltype(c ? k : m)` with one `noexcept` arm is refused though right.
- *Library aliases:* `make_signed_t` and `make_unsigned_t` over 13 enumerations and the character types agree. `underlying_type_t<std::memory_order>` is refused directly and inside `common_type_t`, `remove_cvref_t` and `conditional_t`.
- *`<tgmath.h>`:* 73 of 1,416 calls differ between gcc and clang, all through `roundeven`, `exp10`, `fmaximum`, `fminimum` and `powr`. The first three are refused by the configuration-macro list; I did not run the other two.

**Other**
- `behind_library_name` also follows the chain into the program's own typerefs, the shape of the old B1. The one form I tried (`__remove_cvref`) is refused by another reader, so I have no program for it.
- `A/q/q09.c` (T2-1 in a structure member) verifies, but its binaries agree with the contract, so I do not count it.
- The diff adds no Viper text, hence no `inhale`, `assume` or axiom. `c7-reread-t2.diff` is identical to `frozen/dev9/c7.diff`, and the hashes of `cerastes` and `cerastes-fe` match SHA256SUMS.

**Housekeeping**
- About 50 prover runs, at most four at once, all through `memrun`.
- **Deviation:** I ran the hook six at a time and not through `memrun`, with no prover in those runs.
- Nothing was written outside A by my scripts, and `git status` of W shows only the files that were there before. Six `/tmp/cerastes-diag-*` directories are newer than my start; I cannot tell whose they are and left them.

## Not reached

- `cerastes_whole` and `cerastes_old_value` inside `pure` bodies, beyond the existing tests.
- `#line` as a forgery (T2-2 needs none).
- C qualifier placements beyond about 25; the "200 forms" were not rerun.
- `__typeof__` in C++ over references, which other records refuse.
- Unprototyped functions: `int k();` beside `int k(int)` is a front-end error in C23, and `--std=c17` is refused.
- The 57,000-operand table and the 25,000-row comparison were not rerun, and no test suite was run.
- Whether other C system headers declare overloadable functions: I looked at `<tgmath.h>` only.

