# lint-owner, S19 session 1, report 2

## Outcome
The three decisions are built. The lint over `S/c4-regen` has 0 findings and both lint suites pass.
(W = .claude/worktrees/s19, S = W/build/s19/s1, T = S/lint-tools.)

| run (T/final.log, the lint file unchanged throughout) | result |
|---|---|
| `S/c4-regen` | 19893 files clean (-j4, 1117 s wall) |
| `S/c4-st` (selftest Viper) | 6230 files, no finding in any file; 1 message, the directory has no MANIFEST (as `base/st`) |
| `S/base/vpr` | 19893 files clean |
| testdata + viper-smoke against base's findings | 0 new; 12 gone (written-out minima in the s33 smoke files) |
| test_lint_viper.py + test_lint_mutate.py, every class | 3908 run, 0 failures (T/psuite5.log; my pool T/psuite.py, not run_selftests.py, which rebuilds build/) |
| run_tests.py --check-headers | 16622 ok |
| S/tools/between.py | 0 problems on c4-regen (S/c4-between.log) and on c4-st |

## (1) sep-string.patch
Applied with its fixtures.

## (2) Least statements: the form accepted differs from your wording. Audit AL should read this.
The emission is not one step per least. In c4 no such chain exists (C3 writes those calls out). What stands after a group is:
the old one-line minimum (the leasts nested in it) assigned to `mn__a`, then cap steps without any least, then the binding.
Accepted, and nothing else:
- the line right after the group is `mn__a := M`, holding exactly the group's `lm__`, each ONE leaf of M's minimum tree (read through
  `g ? s : write` and `n > 0 ? s : perm(L)`; a least in a condition is refused). Structure copies keep the one-line form.
- then an unbroken run: each line holds no least and only lowers the step before: a minimum with it as an operand, or
  `c > 0 ? step : perm(lvloc(..))`, either under a guard.
- it ends in `t__`/`amt__` bound to the last step (under the guard, divided, or as is). The other 0081 item 7 checks read from there.
- M itself is judged by `lint_perm_locals` over the view (each `lm__` replaced by the slot's `perm(..)`), as before.
So the per-least chain whose first step stands ABOVE the group (the old c2 `e1e2e_rrcall`) is refused.
**One case beyond "the run ends in the binding":** a literal holder (`least_holder`). Its dividend is the one line right after the group,
and the caps are steps BELOW it: `mn__5 := min(t__6, write / 2)`, `mn__6 := min(mn__5, amt_0)`, `t__7 := mn__6 / 2`. `_least_rows`
follows them: each only lowers the one before, one of them must be the minimum with `write / D`, then `step / N`, N >= 2.

Lines of scripts/lint_viper.py for the audit: `_least_tree` 36317, `_least_unguarded` 36330, `_least_next_step` 36337, `_least_run`
36346 to 36384, the branch in `lint_least` 36431 to 36445, `_least_rows` 35946 (the dividend's steps from 35956).

Refused mutants (`LeastRunTests`, on `range_least_element_array` and `least_holder`): a first step that drops a least; a least that is
two leaves; `max` for `min`; a later step naming the step two above, or another call's; a least in a later step; a later step that does not
lower; a statement between the group and the run, and inside the run; a least read by a row; the first slot's `perm(..)` beside its least;
the literal share step dropped, skipped or turned. The 66 existing least tests pass unchanged.

## (3) Between the names and their call
For a call that takes an `amt__`/`mn__` amount, from the first of their assignments to the call: no call, `inhale` (an accepted least
statement is blank there), `exhale`, `fold`/`unfold`/`package`/`apply`, field assignment, `new`, `goto`/`label`/`while`, closing of the
block, or assignment of a variable any of the amounts reads (line 4227). `t__`-only calls keep the old rule. My own test of report 1 that
let a sibling call stand there now refuses it. Report 1's point about item 1's premise is gone with C3's repair.

## Still as in report 1
Liveness over an address term, and a named amount's guard reading the heap, are accepted for the lowering's temporaries.

## Not run, and one slip
- The whole tree at CERASTES_JOBS=1; lint_mutate's mutants over the regenerated tree; a new timing against base on the new text.
- For a few minutes two -j4 lint runs overlapped (8 jobs), against your limit of 4.

## Files (uncommitted)
W/scripts/{lint_viper,lint_mutate,test_lint_viper,test_lint_mutate}.py; W/scripts/testdata/amounts/ (new, 20 files, 484 KB, needs
`git add`). counsel calls: none.
