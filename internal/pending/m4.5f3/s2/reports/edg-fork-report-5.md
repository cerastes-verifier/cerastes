# edg-fork report 5 (session 2, instance #2): B5 (option P), the final suites, the re-read package

Written 2026-12-11 about 04:16 UTC. [R] = I ran it. Nothing pushed, no rebase, no trailer, nothing under any `third_party/`; the clone is on `219`, clean, its `cerastes` still `53fc340af0`. STOPPED before any merge.

## 1. Outcome

B5 is built as option P (own commit, tests, three proofs). **The tip is `cerastes-ghost` = `0d814cfd06`** in `m4.5f3-fork`, clean. The two 64-bit suites ran once at this tip on the box and show exactly the pin's own differences: **`edg_x86_64` 10, `edg_x86_64_cp` 2** (the eight `GH-postfunc*`/`GH-reg`/`GH-result-name*` .rto mismatches, `cwg1835`, `cwg2881`; and the two `cwg` in `_cp`); imported 9103/9074, edg 84/238, regressions 2/5, stdlib 3/3 non-PASS equal to the expectations; no `GH-spec-only` test among them; both `edgy` exits 0 [R: `runs/suite-final2`, `cmp_run.py`; finished 04:13 UTC, before 05:45]. Box zombies 0 before and after; no container of mine left.

## 2. B5 (P): `f00111ac97`, recordings `1e03d5fa9b`, guard `0d814cfd06`

`spec_only_overload_set` (`expr.c`) and the primary expression's `case sk_overloaded_function`: a set of overloads whose routines are all spec-only (through `fundamental_symbol_of`, so also by using-declarations), named outside spec-only code, is `ec_spec_only_name_in_code` at the name, as a single function is. Tests `GH-spec-only-overload` (5, C++20: requires-expression, SFINAE, a call, an unevaluated operand, a set in the global scope) and `-overload-ok` (a set named in spec-only code; a set that has a function of the program, which stays accepted). C has no overloading. The audit's `h01`, `h02`, `h03` are errors now [R: `w/p8`]. The mixed set is not refused (as you decided; M5 and item 16).
Proofs: **edgy** run c9 at `f00111ac97` (both configurations: only the known cp lines) [R]; the new tests fail on the parent (3 of 5 cases rc 0 or regex; the other two were errors with another message) and pass at the tip, in four modes with `--no_code_gen` [R: `both.sh`]; **through the cerastes front end** (`cfe_tests.py`, 7 of 7 cases) and the corpus compare **7130 files, 0 differ** at `0d814cfd06` [R: `series/cmpfe3-b5.out`].
**A defect of mine, found by the corpus compare, fixed in `0d814cfd06`:** the `case sk_overloaded_function` is also the target of two `goto overloaded_function` from plain-routine and function-template cases, where `sym_ptr` is not an overloaded-function symbol: my first version read `variant.overloaded_function.symbols` of the wrong union member. cerastes's front end segfaulted on `#include <array>` and other libc++ headers (3 of the first 1500 corpus files; cpfe happened not to); a guard `symbol_is(sym, sk_overloaded_function)` fixes it [R: reproduced with the guard removed, rc 139; with it rc 0]. No deterministic test exists (the read is of undefined contents): the corpus compare and the suites are the guard. A first suite run at `1e03d5fa9b` was stopped (container killed, no result used); the suite that counts is at `0d814cfd06`.

## 3. Commits since `a338c80771` (15)

- `152555af3c` Spec-only code cannot declare a tag or an enumerator in a scope that code can see.
- `38a85133ab` Tests of the spec-only series: tag-c case 4 in the configuration that does not lower the IL.
- `bb9ef9f8ec` Spec-only code cannot name an entity that exists, and never marks one.
- `368ed9eb1a` Spec-only code cannot be in a constexpr or consteval function, or in a lambda.
- `2c604bfecb` A statement expression cannot be in spec-only code.
- `bcbba48d0b` A linkage specification cannot be in spec-only code.
- `6676c81c0d` A spec-only routine named by cleanup, new or delete in code is an error.
- `0ffd5e9b1f` Code that spec-only code instantiates is checked as code that is not spec-only.
- `96f48e0d2f` Tests of the spec-only series: the contracts of templates need the lowering of the IL.
- `2d8cebaf05` A statement expression is refused in spec-only code, not in the arguments of other attributes.
- `ce8d30fb63` The recordings of the tests of the fixes of the spec-only series.
- `f9d171a3bb` No name noted for a tag or an enumerator that has none (an error case).
- `f00111ac97` A set of spec-only overloads cannot be named by code that is not spec-only.
- `1e03d5fa9b` The recordings of the tests of the overload sets.
- `0d814cfd06` The overloaded-function check reads only a symbol that is one.

## 4. Diff stat of `src/` since `a338c80771`

```
 src/attribute.c                                    | 196 ++++++++++++++++++++-
 src/attribute.h                                    |  23 +++
 src/decl_spec.c                                    |  20 +++
 src/decls.c                                        |  47 ++++-
 src/error_msg.txt                                  |   6 +
 src/expr.c                                         |  69 +++++++-
 src/pending_changes/gh-spec-only-10-existing.txt   |  24 +++
 src/pending_changes/gh-spec-only-11-constexpr.txt  |  21 +++
 src/pending_changes/gh-spec-only-12-stmt-expr.txt  |  17 ++
 src/pending_changes/gh-spec-only-13-linkage.txt    |  14 ++
 .../gh-spec-only-14-implicit-names.txt             |  21 +++
 .../gh-spec-only-15-instantiations.txt             |  24 +++
 .../gh-spec-only-16-overload-set.txt               |  23 +++
 src/pending_changes/gh-spec-only-9-tags.txt        |  25 +++
 src/statements.c                                   |  51 +++++-
 15 files changed, 566 insertions(+), 15 deletions(-)
```
(Overall:  247 files changed, 2938 insertions(+), 16 deletions(-), tests and recordings included.)

## 5. Binaries at the tip, for the re-read

- `/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5f3/build/m4.5f3/s2/edg-fork/final/cpfe` and `/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5f3/build/m4.5f3/s2/edg-fork/final/cpfe-cp`: the stock front ends built from `0d814cfd06` (`build/m4.5f3/s1/edg-fork/stock/bin/` the same); use with `EDG_BASE=.../m4.5f3-fork/bases/docker/dev-env/gcc` (harness) or `.../clang --clang_version=210108`; `scripts`: `/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5f3/build/m4.5f3/s2/edg-fork/final/../pr.sh file [opts]` runs one file (`BIN=` to pick another, `CPP=1` for cpfe-cp).
- `/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5f3/build/m4.5f3/s2/edg-fork/final/cerastes-fe` (+ `cerastes-fe.sh`): cerastes's front end against the series at the tip, **with the probe row `{"ghost","(D)","r|v|s"}` and cerastes.h's probe macros compiled in** (never committed; the source edits in `m4.5f3-edg` are reverted), so `cerastes::ghost` works; `m4.5f3-edg/build/override/cerastes-fe` is the same binary.
- Parent binaries for contrast: `/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5f3/build/m4.5f3/s2/edg-fork/final/../bins/c12` (`a338c80771`) to `c19`; test sources `/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5f3/build/m4.5f3/s2/edg-fork/final/../src1/`; the harness-like runners `sft2.py`, `both.sh`, `allcmp.sh`, `cfe_tests.py`, `probecmp.py` (auditor's probes, parent vs tip: `series/probecmp.out`, `probecmp2.out`).

## 6. Notes

- The local emulation shows `GH-spec-only-using` case 1 failing for a path longer than the harness's (diagnostics wrap between `variable` and the name; the regex has a literal space); under the harness it passes (c2 to c9, both suite runs). Not edited (it would change the recording's match file).
- Report 4's deviations 1 to 4 stand. Report 4's §5 is now settled by your decision (P built, Q to M5).
- §5.15 of `internal/upstream/attribute-registration.md` has rows S13 to S27 (uncommitted in the main worktree).
- Left in place: scratch under `build/m4.5f3/s2/edg-fork/`, the box's `~/cerastes-edg-suites/` (runs, bundles). No process of mine is running.
Times: B5 and the suite: 03:55 to 04:15 UTC.
