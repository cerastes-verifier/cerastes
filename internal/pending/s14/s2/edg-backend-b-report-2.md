# edg-backend-b report 2 (S14 session 2): the refusal of question 1424

W = /home/matt/Documents/cerastes/cerastes/.claude/worktrees/s14, S = W/build/s14/s2.

## Outcome
The refusal is in `keeps_split` (`src/backend/encode.cpp`), built, clang-format clean. After it none of 57 operator probes ends in exit 3. **The class was wider than the five named operators: `take` and `drop` too.** I refused them as well; record 0077 item 11's refused list needs them added.

## What was tried [R: `S/edg-backend-b/ops/gen.py`, `run.sh`, outputs `ops/pre/`, `ops/post/`; through memrun, 2 at a time]
One program per operation, a getter's value against a ghost or a literal, in `when` (one more in `then`):
`+ - *`, `/ %` (literal; ghost on either side; getter on both), `<< >>` (literal; ghost on either side), `< <= == !=`, `&& ||` with a ghost, `& | ^`, unary `- + ~ !`, `?:` (ghost condition, getter condition), conversions (widening, narrowing, unsigned), `(x != 0) + m`; sequences: length, `==`, concat, `seq_of` of a getter's value, `at`, `take`, `drop`.
- **Before the change, exit 3** ("Quantified arguments can only be used directly"): `/` and `%` (either side a ghost), `<<` with a ghost left operand, `>>` with a ghost count, `at` (ghost index), `take` and `drop` (ghost count, or a ghost sequence with a getter's count).
- Every other operation verified or gave an ordinary error (exit 1: `+G + m > 0` and `seq_of`, real overflow rows).
- `m >> (g(n) & 3)` verified before (a right shift's rows are on the count only) and is refused now, as the record's text refuses it.
- **After:** each former exit 3 is exit 2 at the clause; all others as before.

## The texts
- `/ % << >>`, index: "a division, a remainder, a shift or an index between a getter's value and an expression without one that is no constant, in `CERASTES_KEEPS` (record 0077 item 11: M8)" (your text).
- `take`, `drop`: "a `take` or a `drop` between a getter's value and an expression without one that is no constant, in `CERASTES_KEEPS` (record 0077 item 11: M8)".

## A limit to note
"Constant" means a VIR `Const` node. `g(n) / 2`, `/ 2LL`, `/ INT_MAX`, an enumeration constant and `sizeof` are accepted; **`g(n) / -2` and `g(n) / (int)2LL` are refused** (they are ghosts, so without the refusal they would be exit 3). The message's "no constant" reads oddly for them.

## Test drafts (`S/edg-backend-b/tests/`, not in W/tests)
`pred_walk_reject_keeps_{divide,remainder,shift,index,take,drop}.c`: `rejected cerastes-unsupported_annotation` at the clause, modes c23 and c++20, twins `pred_walk_clause_param.c` (count) and `pred_walk_contents.c` (sequences). Checked through the no-Silicon hook: 12 runs, 0 differ (`drafts_rej.py`). Not run by `run_tests.py`.

## encoding.md
K2 section re-read against il-analyst-l report 2: added the refusal, the permission-term backstop, "equal shapes once". The give-back's condition row is now one fixed text in the lowering (item 2 of my report 1 stands).

## Rechecked with the new build
80 runs of the committed `pred_keeps_reject_*` as before (4 differ only by EDG's numbers for the tags); `cmpspike.py --k2`: 0 unexplained. No `CERASTES_KEEPS` line in `W/tests` or `W/doc` uses a newly refused form (the `100 / k` cases are wholly getter-free).

## Not run
Point 3 of briefing 2 (the proofs); `run_tests.py`; `check.sh`. No counsel call. No process of mine is left. Nothing staged or committed.
