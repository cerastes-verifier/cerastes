# edg-fork-r report 2: R1 and R2 committed on m5b-r (2026-12-23 03:46Z)

**Outcome:** R1 and R2 are committed and proved; no silent shape of T-R is left; a requires-expression in an
attribute's lambda is refused (not fixed). Three commits, not two (the third is your point 1 on R1; fold it into
R1 when cherry-picking if you prefer). m5b-r head `e1d13e0be3`. [R] = run in this session.

## Commits
| commit | what |
|---|---|
| `5a68cb29c4` | R1: a lambda whose declaration issued an error is not rescanned for an attribute; no second error when the substitution issued one |
| `37a500b974` | R1, your point 1: only errors really issued (not suppressed ones) count; to leave the second line out, not repeated ones either. No test can tell it apart from `5a68cb29c4` (case 14 holds it: it needs the repeated count for the declaration's mark) |
| `e1d13e0be3` | R2 |

## Proofs [R] (native stock build, clang-21)
- R1: `GH-postfunc-subst-error`, exact comparison with the recordings (`r/recdiff.py`): at `c7c4769bca` 3 differ
  (10, 11, 14), at `5a68cb29c4` 0, at `37a500b974` 0, at `e1d13e0be3` 0. Recordings unchanged.
- R2: `GH-postfunc-subst-error-lambda` at the parent `37a500b974` 0 ok / 20 FAIL (12 accepted with no error, the
  rest internal errors or other messages); at `e1d13e0be3` 20/20, recordings match. `-lambda-ok` 9/9 on both.
- All 112 `GH-*` tests with `r_` attributes, run the harness's way (the corrected tools; `edgyrun.py --dump`, 811
  cases, cpfe and cpfe-cp), `c7c4769bca` against `e1d13e0be3`: whole outputs equal except the compile time in the
  IL display and `GH-postfunc-subst-error` 10, 11, 14 (cpfe). `GH-spec-only-empty-decl-c` cannot be run by the tool
  (per-case types in its header): same on both.
- The new tests with the corrected `sft2.py` and `edgyrun.py`: as above; `edgyrun.py --record` leaves the committed
  recordings unchanged and `--compare` reports no difference for the three tests. `edg_x86_64_cp/changes.log` has
  the 29 `REQUIREMENTS NOT MET` lines (as the neighbours).
- On the upstream merge (detached, the three commits cherry-picked onto `81af5f444b`, no conflict): the three
  tests match and 937 runs of the attribute tests (option sets crossed with cases) equal those of `m5b-r`. The 50 upstream commits have no hunk inside the four
  functions edited (`copy_template_param_lambda_expr`, `scan_lambda`, `scan_decltype_operator`,
  `scan_requires_expr`).
- Not run: EDG's harness (`edgy`, box), 32-bit, any cerastes build.

## Your four points
1. Counting: `reported_error_count()` = issued minus suppressed; a demoted error is a warning in the counters.
   The declaration's mark is per closure class (that lambda's own scan) and only ever makes the substitution fail.
   It also counts "not issued because issued before" (the prototype instantiation; without it case 14 breaks):
   such an error was issued. Two instances of one bad template (probe `r/probes/e-two2.cpp`, same on the parent
   except the new third line): body error: `f<int>` prints the body error, `f<long>` the substitution error
   (the body error is not repeated); declaration error: the declaration's line once and the substitution error
   for `h<int>`, nothing more for `h<long>` (the front end does not repeat an identical diagnostic); silent
   shape: one substitution error for `k<int>`, nothing for `k<long>`. Every program still has an error.
2. requires-expression: cause in T-R section 5. A right evaluation needs the template arguments at every level
   for the rescan (not a few lines), so R2 refuses it, satisfied or not; concept-ids are right and stay. No
   separate commit. Reproducer without attributes: `r/bug-requires/` (`results.txt`: gcc 15.2 and clang 21 accept
   all four cases, the fork rejects all four); unmodified upstream not run.
3. Body `decltype`: issued only inside the lambda of a registered attribute, never under a template
   instantiation scope; the substitution flag is off while that lambda's tokens are scanned, so ordinary
   templates copied then behave as before. Tests: `-lambda-ok` cases 4 to 6 (SFINAE by `decltype`, a generic
   lambda in a callee's signature, a requires-clause).
4. Done (above).

## Beyond what was proposed, for the audit
- `il.c`: the preliminary `copy_type_with_substitution` of the lambda's type is skipped for attribute lambdas
  (it raised the "missing default rescan info" internal error); the scan finds the errors.
- Behaviour now refused that was accepted: a satisfied requires-expression in such a lambda.
- A body error whose text was already issued when the declaration was rescanned for the instance can give two
  lines (the error, then the substitution error): `r/probes/x-x_typename.cpp`.

## Still silent or open
- Silent: nothing found (440 probe programs at `e1d13e0be3`: no internal error, and none of the 90 accepted has an error type or node in the IL display).
- Not tried: coroutines, statement expressions, `__if_exists`, splicers/reflection, pack indexing, Microsoft
  modes, lambdas in default arguments of the *template* (not of the lambda), attributes of typedef function types
  (no templates there), C (no lambdas).
- Unchanged and as before: function parameters and the result name inside a rescanned lambda are unsupported;
  a requires-clause on such a lambda is refused as "not a templated function"; `explicit(requires ...)` in a
  local class of such a lambda gives parse errors (on the parent too).
- For session 2 (Part U): the requires-expression evaluation above.

Files: `/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m5b/build/m5b/s1/r/table-TR.md`, `/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m5b/build/m5b/s1/r/upstream-section.md`, `/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m5b/build/m5b/s1/r/bug-requires/`, `/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m5b/build/m5b/s1/r/probes/`.
Left behind: `/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m5b/build/m5b/s1/r/stock` (at `e1d13e0be3`), `/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m5b/build/m5b/s1/r/parent-build` (at `37a500b974`). The probe worktrees are removed;
no processes are running.
