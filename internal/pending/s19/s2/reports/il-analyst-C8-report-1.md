# il-analyst-C8, report 1: question 2240's option (c) is built and frozen as c2; no STOP

**Outcome.** A copied loop pointer (`int *r = q;`, `r = q;`, chains, `(r = q)`) and `q++`/`q--`/`(r = q)` used as a value now end in `lifetime` at the pass or return instead of exit 3. No row stands at the copy. Self-test 0 problems; no lost verdict.

## Point 0 (on frozen/c1; /home/matt/Documents/cerastes/cerastes/.claude/worktrees/s19/build/s19/s2/c8/p0_*.c)
- Counsel's ordering-only program with `int *r = q; return (int)(r - a);`: verified on c1 and still verified now. (Its `decreases` had to be an int counter: a pointer difference there is rejected.)
- `sinki(q++)` after that loop: exit 3 on c1; now `lifetime`.
- Also exit 3 on c1 and fixed: `sinki(q--)`, `return q++`, `r = q; s = r; sinki(s)`, `sinki((r = q))`.
- Verified on c1 already, unchanged: `sinki(++q)`, `sinki(q += 1)`, `sinki(q + 1)`, `int *r = q + 1`, `sinki(&q[0])`. Ghost pointer locals are rejected, so they are not in the closure.

## Places (/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s19/build/s19/s2/c-wt/src/vir/lower.cpp)
- `loop_copied(const Stmt&, ...)` :25313 and `loop_copied(const Expr*, ...)` :25345 (new).
- `loop_stepped_value`: `while (loop_copied(...))` in the Local case :25391; new `case Expr::Kind::AssignE` :25404 (`yields_old ? b : a`).
- Comment of member `loop_written_`. `stmt()` not edited.
- What counts as copied: a pointer variable given a `loop_stepped_value` by `Decl`, `Assign` or `AssignE`, repeated until nothing is added. Flow-insensitive: `h = n;` before a loop that steps `n` counts too (`own_walk_dispose_after`). The local declarations of the same name that VIR makes for instance arguments count as well (seen with a debug print, since removed).
- Self-test: `selftest_cases119.inc`, lambdas `copied` :582 and `incremented` :667, 7 cases `lend_loop_pointer_{copied,copied_kept,assigned_returned,chain,assign_value,incremented,incremented_kept}`.

## What ran
- Self-test on the lane (il8-st2): 6251 lowering, 2012 rejection cases, **0 problems**. It only writes the Viper, so the 12 `lend_bound_conditional*`/`lend_loop_pointer*` cases also ran through Silicon: **12 passed** (il8-cases). The first self-test run (il8-st) failed on my own expectation for `incremented` (1 lifetime check expected, 3 exist); I read the dumped Viper and Silicon's 4 errors before writing the four expectations.
- Tests `/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s19/build/s19/s2/tests-c/e5/c8_*.c` (17; generator /home/matt/Documents/cerastes/cerastes/.claude/worktrees/s19/build/s19/s2/c8/gen.py), through the harness, both modes plus native: **76 passed, 0 failed** (il8-rt2). Right forms verify (tie `q == p + i`, or the `&p[i]` form of it); wrong forms give `lifetime`, no exit 3. A copy of a truly dead pointer gives two errors, at the copy (the copy's own liveness row, as before) and at the pass.
- Regeneration with frozen/c2 (19,975 programs, 0 missing; /home/matt/Documents/cerastes/cerastes/.claude/worktrees/s19/build/s19/s2/c2/vpr, cmp.txt): 86 `.vpr` differ from S1's base, no map; **12 beyond C6's 74** (6 sources x 2 modes), C6's 74 unchanged. `/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s19/build/s19/s2/c2/inv_e5.py /home/matt/Documents/cerastes/cerastes/.claude/worktrees/s19/build/s19/s2/c2/cmp.txt`: **96 of 96 lines restored**; no new shape for unname.
- The 12 newly changed units, each a pass or return of such a local: `own_walk_handover_lent`, `own_walk_dispose_after` (`nodes_dispose(h)`), `pred_addr_loop_assign`, `_assign_stale` (`push_val(head, i)`, `nodes_dispose(old)`), `_build_null_nofold` (`nodes_dispose(head)`), `_filter_alias` (`return out`). Silicon (il8-units): **12 of 12** give their expected verdict, categories and lines.
- `format.sh --check`: clean.

## Frozen
`/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s19/build/s19/s2/frozen/c2`; `refs/tmp/s19-s2-c2` = b34200b285 (all of c-wt, edg-backend-5's two files included); both written to `/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s19/build/s19/s2/audit-c/BUILD`. `cerastes` and `cerastes-fe` are byte-identical to those the regeneration used; the self-test binary is the rebuilt one.

## Open
- The c8 tests are not in `tests/`: whoever moves them names them and adds twin lines.
- Record 0086 "Existing Viper that changes" may want the figure for item 10 (c): 86 files (with E5 as built). Not mine to edit.
- Not run: the rest of the tree through Silicon (its Viper is unchanged against c1/base), mutants, lint suites. Counsel calls: none.
