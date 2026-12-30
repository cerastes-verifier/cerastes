# Audit AL, report 2: the fixes of round 1's findings

(S = W/build/s19/s1, B = S/audit-al2. Snapshot `refs/tmp/s19-s1-l2` = acf165d979, read in S/l2-wt; the same lint file as W/scripts/lint_viper.py and S/lint-tools/al-final.py.)

## Verdict: pass, with two should-fix items
Nothing blocks. Findings 1, 2, 4 and 5 are closed. Finding 3 is closed for the names, the calls and the bound rows, not for all `perm(..) >=` rows. Both should-fix items are lines the base's lint refuses and this one accepts.
Neither lets through more than the base already accepts by another spelling, and the call's own exhale still checks the amount. No wrong program is involved.

## Blocking
None. One accepted text does meet question 3's wording, so the orchestrator should know it: **a call put into `if (1 == 0) { .. }`, or removed together with its rows and names**. No row and no Silicon check sees it.
The base's lint accepts a call in a false block and a removed call too (3 range files and 2 cell files, both lints run). It is about control flow, not amounts, and this diff neither opens nor widens it. The new rule even refuses a dropped cell call whose names are kept, which the base accepts.

## Should fix
**1. New in this diff: `perm_value_ok` (3888) accepts a quotient as the last arm of a conditional.** `_whole_quotient` returns None for `c ? a : b / n`, and the text falls through to the generic conditional rule. On a range amount `t__N`:
`(1 == 1) ? write : L / 2`, `none : L / 2`, `L : L / 2`, `L / 2 : L / 2`, `(L == none) ? write : L / 2` (L the liveness). Base and l1 refuse all of them, l2 accepts (3 real files).
The base accepts `(1 == 1) ? write : (L / 2)` and plain `write` there, so only the spelling is lost. `amt__` and `mn__` are not affected: other rules refuse them.
Fix, after the `if div is not None` block: `if _perm_divisor(text) is not None: return False`. In a scratch copy (B/fix.py) the forms are refused, and 84 files stay clean (60 real, the fixtures, my 13 new texts).

**2. `_amount_row_ok` (3403) accepts vacuous rows that the base refuses on held and `static` lends.** Report 2 of lint-owner-2 calls this loss closed; it is closed for the comparison sign only. Same mutant on both trees, 37 of 59 held files, 104 `perm(..) >=` rows:

| mutant | base refuses, l2 accepts | both accept | both refuse |
|---|---|---|---|
| `(1 == 0) ==> (perm(..) >= amt__1)` | 51 | 46 | 7 |
| `perm(..) >= ((1 == 0) ? amt__1 : none)` | 58 | 46 | 0 |
| own amount dropped from the sum | 1 | 29 | 0 |
| `==` of a sum term turned to `!=` | 2 | 28 | 0 |

Both lints accept the same row replaced by `assert true`, so no strength is lost. Fix, true of 2,099 changed files: (a) the leftmost leaf of `S` is an `amt__N` or `t__N` (6,380 rows, 0 exceptions);
(b) a row's guard is the guard in that amount's own value (197 guarded rows, 0 exceptions). The turned `==` needs the sum-row model, which I would leave.

## Question by question
1. **Round 1's mutants, run again** (B/m1 to m8, m10, m11): every form of findings 1 to 5 is refused. m10: 728 mutants on 26 real files, 716 refused; the 12 accepted are another group's minimum, as before.
   `lint_mutate.py`, `amt-*`, 60 real files, 2 a class: 0 accepted; `amt-step-skipped` had 2 in round 1. Three classes had no mutant in this sample (`amt-guard-dropped`, `amt-guard-swapped`, `amt-not-output`).
   New mutants (B/n1.py, three or more a finding): refused, except those named here.
2. **Losses:** the two items above. `<=` for `>=` is won back: 0 lost of 104. The bound rows are stricter than the base's on 49 of 94.
3. **"Still accepted":** only the call in a false block or removed, above. For the rest the callee's precondition or the exhale checks the amount (read in the emitted text, not run through Silicon).
4. **Too narrow?** Not found. I wrote 7 right programs and emitted 13 texts: two calls with guarded ranges, a literal beside a cap, a `static` lend in a loop, nested calls, `?:`, `&&`, `switch`, `do`, member pointers.
   All 13 are clean. One mode (`e7`, C23) was refused by the front end (`unsequenced_calls`), so the lint did not see it.

## Notes (all fail closed or equal to the base)
- A guard may still read a permission through another local: `zz := L == none` (`Bool`) or `zz := L` (`Rational`), then `((zz) ? mn__2 : write) / 2`. The base accepts the `Bool` form on a range. The encoder writes no such local.
- Range amounts `t__N` keep the base's freedom: the call may take `write`, `none` or `t * 2`, and the bound rows may be weakened or dropped. On `two_ranges` the two amounts may also be exchanged, or one taken twice (l2 only: no base file has that call). Item 11's new rules are for `amt__` and `mn__`.
- A `perm(..) >=` row dropped, or over another place (229 pairs), passes in both lints.
- `quasihavoc` before the call passes, in the base too; it only forgets a value.
- The 12 new test methods and the changed ones each refuse a real wrong line. None covers the two items above.

## What I ran against the brief
**The brief says no verifier; I ran it twice by mistake.** I passed the zero-timeout hook as an environment variable, which does nothing, so `e1_two_ranges_guards.c` was really verified in C23 and C++20 (both "verified", through `memrun`, under 40 seconds in all).
All later runs used `--cerastes_verify_selftest=silicon_timeout`. Nothing is left running, and I wrote files only in B.

## Not checked
- The paired comparison stopped at my time limit: 37 of 59 held files, 32 of 60 others (no loss in the others).
- lint-owner-2's whole-tree runs and full suites. I ran AmountNameTests and LeastRunTests only (49 tests, pass).
- The scratch fix of item 1 over the whole tree or the suites; the rules (a) and (b) of item 2 are measured by a scan, not built.
- `scripts/lint_mutate.py` (not in this diff) and Part A's `src/`.
