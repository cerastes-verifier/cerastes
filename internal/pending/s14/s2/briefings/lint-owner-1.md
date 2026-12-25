# lint-owner, briefing 1: the lint of Part F (role name `lint-owner`)

You are a test-mutator instance that owns the Viper lint. Read `$S/briefings/common.md` first; then record 0077 items 2 to 7, 11, 12, **13**, 14; record 0067 items 1, 3, 17, 19; `$W/internal/notes/s14.md` ("For Audit FL's brief"); `$W/internal/notes/s9.md`, its last section; session 1's `lint-owner-d-report-1.md`, `lint-owner-b-report-1.md` and `-2.md`, `audit-r3-report.md` (all in `$W/internal/pending/s14/s1/`); K1's code in `scripts/lint_viper.py`.
**Your files:** `scripts/lint_viper.py`, `scripts/lint_mutate.py`, `scripts/viper_tokens/`, `scripts/token_check.py`, their tests (`test_lint_viper.py`, `test_lint_mutate.py`, `test_viper_tokens.py`), `scripts/testdata/`. No verifier run; lints with `CERASTES_JOBS=1`, 4 when you lint a corpus.

**The work:** K2's shapes, default deny, by positive identification, beside K1's rules (which must accept and refuse exactly what they do today):
1. `pgw_<g>` by its exact body, only over the wrapper of the predicate that `pg_<g>` is over; used only inside a wand.
2. The wand with conjuncts: `(acc(PW(a), write) && WHEN) --* (acc(PW(b), write) && THEN)`. One wand shape per loop: every occurrence of the loop's wand (invariant, entry, step, `apply`s, guard, rows) is the same text but for its arguments and ghosts. In WHEN only ghosts, literals, `pgw_(a)` and operators; in THEN `old[lhs](pgw_(a))`, `pgw_(b)`, ghosts; the left side never names `b`, `old[lhs]` stands nowhere else.
3. The ghosts: declared, reset, assigned at the entry and in the step only; `invariant w_g<k> == ...` for each; `w_g<k> := w_n<k>` behind the step's block.
4. The step: K2's link row before the `package` with the `fold`; the `else` with its test over exactly the ghosts and its one-line script; no other `package`.
5. The give-back with K2's guard, the liveness row, the WHEN row over `pg_` (not `pgw_`), then `fold`, `apply`, `unfold`.
6. Item 6's rows for K2 at every end and back edge that item 6 names, the ghost binders used only as whole arguments; K2's own row behind the ordinary rows; from a block's first leak row only leak rows follow.
7. `KIND_IDS` for item 12's lines, with the two marked ids of common.md.
`lint_mutate.py` classes: the condition dropped from a wand, from the give-back's row; the fact weakened in one occurrence; a ghost's assignment dropped, moved or stale; the `else` package without its test; the link row dropped, weakened, re-aimed; `old[lhs]` dropped; a K2 leak row dropped or its guard weakened; the two marked rows swapped.
Also from session 1: `audit-r3-report.md` names three texts of a loop without its test that still pass (older; `s9.md`): leave them unless one of your rules closes one for free.
**When:** start now from the record and from K1's rules; the planning's `vpr/b*.kw.vpr` are the older form; il-analyst-l writes the target text of table T-O into `$S/il-analyst-l/target/` in about half an hour, and `$S/part-f-rows.md` with the real emitted text later (it wins). Hand back (report 1, `$S/lint-owner-report-1.md`) when your rules accept the target texts and refuse the planning's must-fail variants whose fault is a shape; I resume you with the real regeneration.
Hand back early if the emitted text contradicts the record: do not widen a rule to fit it.
