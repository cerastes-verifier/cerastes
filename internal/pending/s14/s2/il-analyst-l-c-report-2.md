# il-analyst-l-c, report 2: re-read RF finding 1, a literal operand behind a ghost guard (S14 session 2, 2026-12-25)

## Outcome
Fixed in `keeps_side`: an obligation with no variable and no getter application is evaluated; true: not written, on either side and in the give-back's `pg_` row; false or of a form not evaluated: `internal_error`
"an obligation of `CERASTES_KEEPS` over literals alone that does not hold ...". No decision needed. My probes had no literal operand behind a ghost guard, so report 1's "no class is left" was wrong.

## Measured [R]
- His 60 files (`audit-rf/fz/a`; 37 hit the backstop before): 60 accepted through the no-Silicon hook, 0 backstop. His control (`fz/b`, 100): 100. A fresh set, `fuzz2.py 60 20261225`: 60.
- His `check.py` (each wand side against a C evaluator, give-back row against the left side): 0 problems on all three sets (360, 600, 360 functions; 288,000 / 480,000 / 288,000 evaluations).
- Silicon on 12 of the 37: 10 ended with verdicts, source rows only (the random clauses are mostly false), no exit 3; `f7`, `f13` ran into the 300 s limit (no verdict; he had two such files too).
- `fix/k_half.c`: verified (16 s). `rd/c_gzero.c` (divisor 0): the new `internal_error` (the reader's refusal is edg-backend-c's).
- Self-test: 5,382 lowering and 1,689 rejection cases, 0 problems; against `f2/st` only `s14f_guard_literal_operand`'s 2 files are new. The 5 `s14f_guard_*` cases: 5 passed in Silicon. Lint on them and 10 of the random files: 15 clean.
- My 57 probes: Viper identical to report 1's run. The kept-walk tests and doc examples (166 files): no change from this fix (the differences from the earlier regeneration are tests added or edited since).

## Changed
- `src/vir/lower.cpp` (md5 8fbab12df29412536b2f4367624b5467): `keeps_side`'s closed-obligation branch; `is_variable_or_getter`, `closed_truth` (literals, their negation, comparisons, `!`, `&&`, `||`; any other form: none, so internal error).
- `src/viper/selftest_cases103.inc`: `s14f_guard_literal_operand` (`i == 0 || (.. / 2 .. % 3 .. >> 1)`; no `(2 != 0)`, `(3 != 0)` in the text); an order assertion in `s14f_guard_defined_under_ghost` (his note 4).
- `scripts/check.sh`: `VIR_CASES_MIN` 5382.
Unguarded closed obligations (`g / 2` alone) are no longer written either; none of the kept-walk tests present at both regenerations (10:41 and after the fix) changed, so none had one.

## Not done
The reader's part (refusal of a zero divisor, a count or index out of range; converted literals, his finding 2) and the must-fail tests of guarded obligations (finding 3) are others'. Not run by me: `k_half.c` as a committed test.
No counsel call; no process of mine left.
