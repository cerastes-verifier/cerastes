# Audit of S17, Parts A and B (snapshot 87009fa83c; one round, before Commit 1)

**Verdict: not ready for Commit 1 as the record stands. 4 blocking items, all in attack 2 (a program that `cerastes verify` accepts is stopped
or crashes, outside the remainder that record 0008 lists).** None is a hole in the verifier: nothing reaches `cerastes verify`. I know no header fix
for 1 and 3; all four can be closed by sentences in the record (items 6, 7, 10) and on the page. 5 should-fix, 8 notes.

Paths: A = build/s17/s1/audit-wt, U = build/s17/s1/audit. Programs: U/p. "Both" = g++-16 (16.0.1) and 16.1.0. Every program below that is called
*verified* was run through `cerastes verify --std=c++20` (memrun, one at a time) and accepted. Without the opt-in each exits 0 (3: at -O2).

## Blocking

**1. A name is `const` in a C++26 contract, so an overloaded pure function can resolve differently: false stop.** Both compilers, levels 1 and 2, -O0 and -O2.
include/cerastes_run.h:700-702 (`pre`, `contract_assert`); record 0008 item 10 lists only the form that does not compile. `U/p/ovl.cpp`, verified:
```cpp
#include <cerastes.h>
CERASTES_PURE int tag(int*) { return 1; }
CERASTES_PURE int tag(const int*) { return 2; }
int main() { int x = 0; int* p = &x; CERASTES_CHECK(tag(&x) == 1); return *p; }
```
`contract violation in function int main() at ovl.cpp:8`, SIGABRT. The verifier reads `tag(int*)`, the build calls `tag(const int*)`. It needs `&local` (or an
element's address) and two overloads that answer differently, so it is rare. The header cannot undo it: list it in items 6 and 10 and on the page.

**2. A ghost sequence gives made-up values on the path the program IS on: crash or hang.** Both, levels 1 and 2.
cerastes_run.h:355-370, 601-634. Item 6 speaks of "a path that the program is not on" and item 4 says a function's "own guards protect its divisions and reads". Neither covers
these, and item 6's way out (`cerastes_old(g) == 0 || E`) does not apply. All verified:
- `U/p/seqdiv.cpp`: `CERASTES_CHECK(100 / cerastes_seq_len(cerastes_seq_of(int, 1, 2)) == 50);` SIGFPE at -O0 (runs through at -O2).
- `U/p/seqdiv2.cpp`: `100 / cerastes::seq<int>(4, 5).front() == 25`: the same.
- `U/p/seqlast.cpp`: SIGSEGV at -O0, endless at -O2 (killed after 8 s):
```cpp
CERASTES_PURE int least(cerastes_seq(int) const s)
    CERASTES_REQUIRES(cerastes_seq_len(s) >= 1) CERASTES_DECREASES(cerastes_seq_len(s))
{ return cerastes_seq_len(s) == 1 ? cerastes_seq_at(s, 0) : least(cerastes_seq_drop(s, 1)); }
...  CERASTES_CHECK(least(cerastes_seq_of(int, 5)) == 5);
```
A pure function that requires a non-empty sequence is always run outside its `requires`. Say so in items 4 and 6 and on the page (whose sentence "a program that `cerastes verify`
accepts is never stopped for a value that nobody could compute" is false here); the way out is `#ifdef __CERASTES__`.

**3. Level 2 turns a tail call into a real call: stack overflow.** Both, -O2. cerastes_run.h:712-713. `U/p/tcov.cpp`, verified:
```cpp
int down(const int n, const int acc)
    CERASTES_REQUIRES(0 <= n && n <= 100000000 && 0 <= acc && acc <= 100000000 && n + acc <= 100000000)
    CERASTES_ENSURES(r, r == n + acc) CERASTES_DECREASES(n)
{ if (n == 0) { return acc; } return down(n - 1, acc + 1); }
int main() { return down(1000000, 0) == 1000000 ? 0 : 1; }
```
-O2 without the opt-in and at level 1: exit 0. -O2 at level 2: SIGSEGV. (At -O0 it overflows without the opt-in too.) The same for a `void` function (`U/p/nested_r.cpp`, verified).
Item 6 counts only the stack of predicates and pure functions; the function's own recursion belongs there, and on the page under "its cost".

**4. The type of `cerastes_old(e)` is not `e`'s type: false stop.** Both, level 2. cerastes_run.h:754-755. `U/p/typ.cpp`, verified:
`CERASTES_ENSURES(sizeof(__typeof__(cerastes_old(*p))) == 4)` with `const int* const p`: violation, because the size is 1 and no mark is set. (`sizeof(cerastes_old(*p))` itself is
refused by the verifier, `side_effect_not_evaluated`.) Exotic; one clause in item 10 is enough.

## Should fix

**5. Four rules of items 3 to 5 have no pin** (briefing item 5). I ran the whole lane (g++-16, both levels, -O0 and -O2) over 30 mutants of the header; these survive, against
"all killed" in test-mutator-report-1.md:
| mutant | rule | proposed pin (passes today with both compilers; fails on the mutant) |
|---|---|---|
| `strlen_` returns 0 after the mark (:322) | item 5, last bullet | `U/p/pin_strlen.cpp` (verified as `strz.cpp`): SIGFPE |
| `cerastes_owns` evaluates its operand before the mark (:738); the same for `cerastes_live`, `cerastes_owns_range` | item 5, first bullet | `U/p/pin_operand.cpp` (verified; for `cerastes_owns`): SIGSEGV |
| `seq_len_` = 1 (:355); `empty()` false (:606); `==` false (:688) | item 4, the empty sequence | `U/p/pin_seq.cpp` (verified): SIGSEGV for each |
| the destructor keeps the mark (:89) | item 3, "nor sees one" | `U/p/pin_seen.cpp` (not run through the verifier: it calls an atom in code): exit 1 |
Also surviving: an element of 1 instead of 0, both spellings (:370, :616, :628, :633); a `cerastes_owns` that loads its place (:738; `uninit.cpp` does not see it). Equivalent or harmless,
no pin needed: the constructor keeping the mark, and the clause without `static_cast<bool>`.

**6. Three forms compile and are not checked, not two.** Record item 10 and the page. A function *defined* in C (or in a file built without the define) is not checked when C++ calls it, although
its header carries the contract: `U/mix` (`half.h`, `half.c`, `main.cpp`): `half(-2)` under `CERASTES_REQUIRES(x >= 0)` exits 0 with both compilers; with `half` compiled as C++ it stops. The page invites the
mistake: "a caller that breaks a precondition stops at the line of the contract" and "a project of both languages can set it for every file". g++ checks in the callee's definition.

**7. The header's template parameters are ordinary names** (cerastes_run.h:147, 189, 308-524: `N`, `I`, `U`, `E`, `A`, `B`, `C`, `S`). `#define N 10` before `#include <cerastes.h>`, or `-DN=10`, builds without the
opt-in and verifies (`U/p/names2.cpp`), and with it stops at `cerastes_run.h:148: template parameters not deducible`. `cerastes.h` uses only `T`, `F`, `Free`. Spell the new ones like `cerastes_u_`.

**8. UBSan reports a correct program** (level 2, both optimisation levels, 16.0.1; "prints something else"). cerastes_run.h:457-467. `U/p/ubnull.cpp`, verified: `CERASTES_ENSURES(cerastes_old(*n) > 1 ? cerastes::owns(r->v) : r == nullptr)` with `r` null
prints `runtime error: member access within null pointer` under `-fsanitize=undefined`. The advisor foresaw it (1312); the record and the page do not say it. The C spelling is not affected by design (mark first).

**9. The violation text of the snapshot is not what the record says.** Item 3 and the page: "the macro's name". The snapshot prints `::cerastes::detail_::nested_() || ::cerastes::detail_::clause_ {}(static_cast<bool>(__VA_ARGS__))` with `-I`, and
the name only with `-isystem`. The live header has since gained `#pragma GCC system_header`, which makes the sentence true. That line is **outside this snapshot**: I only ran the lane once with it (90 passed) and saw
`-Wsign-compare` in a user's clause still reported. No test pins the text.

## Notes

10. `scripts/run_contracts.py:252-260`: a `refused` verdict checks the text of the first error, not its line. Several texts are generic (`cannot convert`, `no match for`, `operands to`, `invalid conversion`, `static_cast`), so a refusal at another line would pass. I found no such case today. `refused <text> @ L<n>` would close it.
11. `scripts/test_run_contracts.py`, `header_problems`: compares names and, for functions, the number of parameters. It does not see a macro's parameters, a parameter's type, or a function that became `= delete`. By reading only; the lane covers most of it.
12. Item 10, "each names the line": an operand beside an unknown is bound to a reference, so an in-class `static const int` without a definition is a *link* error at -O0 and builds at -O2 (`U/p/stat.cpp`). The verifier refuses such structures today (M7).
13. `-fcontracts-client-check=all` (not a default) makes both compilers crash on the clause (`internal compiler error: in gimple_add_tmp_var`; `U/p/thr.cpp`). Perhaps a word on the page.
14. A user macro named `pre` or `post` defined after the include removes the contracts silently (`U/p/premac.cpp`: `#define pre(x)`, exit 0).
15. Item 4, "or a template's `const T&` (... may never end)": it can also be a false stop, since the template sees another type (`U/p/esc.cpp`, K=3). The verifier refuses templates.
16. The lane prints a note and is green when `build/env.sh` names an older GCC, even with a g++-16 on PATH (`run_contracts.py:221-225`). Documented; two of the CI profiles name GCC 16.
17. `CERASTES_REQUIRES(a, b)`: the opt-in drops `a` with a warning only (`U/p/comma.cpp`); the verifier refuses the form.

## Reproduced

- **Attack 1, nothing found.** Refused by `verify`: `-DCERASTES_RUN_CONTRACTS` alone, `=1`, `()=1`, with a space, `--define_macro`, `--define`, a newline inside a `-D`, `-include`, `@file`, `\u0052`; in the source: `#define`, a spliced name, `%:define`, `CERASTES_RUN_H`; a direct include (before, after, and behind a defined `CERASTES_H`).
- **No change without the define:** `-E -P` and `-E -dM` equal, base against snapshot (g++-16 C++26 and C++20, clang++-21 C++20), C23 with and without the define; the front end's `-E` in C++20 and C23 equal, `cerastes_run.h` never opened. One file each, not the il-analyst's 360 and 44.
- **The lane:** 90 of 90 with both compilers; its self-test, 53 OK. With a TMPDIR the container cannot see the canary failed and all 90 were red, as it should be.
- **The sweep:** level 1, 693 programs, -O0 and -O2, g++-16: 659 same, 5 refused, 29 no-base, 0 stopped or different. Level 2, widened: I added the missing `const` to copies of the programs (`U/autoconst.py`): 644 of 693 now build and run, 320 as they are and 324 with `const` added: 0 stopped, different or timed out.
- 17 of the 30 mutants are killed by the lane, among them: nested clauses judged, no `asm`, unknown to `int`, bool without the mark, both resets gone, `forall` without the mark, false clauses reported.
- Ran correctly with both compilers at both levels, -O0 and -O2: threads, a static initializer, a static destructor (`thr.cpp`); constructors, destructors, `noexcept`, variadic, large results, `longjmp`, exceptions, lambdas, templates, user `operator==` (`cg.cpp`). With 16.0.1 only: `pre` and `post` as names, repeated contracts, `extern "C"`, macro names and `(` in postconditions, the operators and conversions of `unk.cpp`; ASan with UBSan, `observe`, outlined checks and LTO on `thr.cpp` and `cg.cpp`.

## Not reproduced, not determined

- The sweeps with AddressSanitizer and with 16.1.0; the 3,170-program compile counts; the throwing predicate; the clang4 run.
- 2,481 verified programs have no `main` and are never run by any sweep: what their clauses do at run time is not known. A generated caller would settle it.
- The live `#pragma GCC system_header` beyond what item 9 says, the finished page and Part D's examples: not in the snapshot.
