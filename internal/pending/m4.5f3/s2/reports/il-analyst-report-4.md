# il-analyst report 4 (M4.5f3 session 2, Part B): fix (C), the counted pair as ONE assertion; proof green; no Silicon run

Outcome: at the loop's entry and back edge the counted pair is one assertion with one map row and one text; fix (A)'s leak rows are unchanged.
Self-test 4384 lowering / 1086 rejection cases, 0 problems, old outputs identical to `base/selftest`; regen4 vs `base/vpr`: only F3's files differ;
`format.sh --check` green. Verifier runs used 0 of 3. Nothing running.
Binaries (live, not frozen): `build/cerastes` c4c6acb656cd, `cerastes-fe` 8464cc95eb7d, `cerastes-vir-selftest` eda80e285786.

## What changed [R]
- `src/vir/lower.cpp` `instance_rows`: for the later instance of the counted pair (`counted_pair`, at a loop) the separate pair row and the separate counted
  held row are replaced by one `emit` at the place where the held row stood (before the liveness row; the strict pair rows of everything else untouched):
  `((a != b) || (a == null)) && (perm(P(b)) >= ((a == b) ? (2 * write) : write))`. Emitted: `regen4/tests/memory/negative/pred_loop_pair_back_edge.c.c23.vpr`
  `assert ((v_a__0 != v_c__3) || (v_a__0 == null)) && (perm(P_nodes__1(v_c__3)) >= ((v_a__0 == v_c__3) ? (2 * write) : write))` at the entry and in the loop (lines
  ~224 and ~241); no separate `assert v_a__0 != v_c__3` / pair row any more. The earlier instance keeps the plain held row.
- One text, one map row (`.vpr.map` rows 227 and 244 of that file): "this loop's invariant needs `nodes(a)` and `nodes(c)`, held once each (twice when both are for the
  same empty object), which the function does not hold when the loop begins / when an iteration ends" (the back edge's with the note "this is the loop invariant"). It
  reads true in the three failing states of the coordinator's list: equal and not null (not allowed); both null with fewer than two held (twice needed); distinct with
  `P(b)` not held (held once each, not held). Both conjuncts' errors map to the one row, so the driver's dedupe (report.cpp:212-223) leaves one `permission`.
- The leak rows of (A) unchanged (`regen4/.../pred_loop_pair_back_edge.c.c23.vpr:247-248`).
- `src/viper/selftest_cases62.inc`: `seqb_pair_alias_fails_at_the_pair_row` and `..._two_nulls_one_held_fails_at_the_counted_row`: the position-map check now finds
  2 checks (the combined row and the liveness row) instead of 3, `fail_only(..., 2U, 0U)`. **Expectation for the .vpr (consequence 2 of Audit B's addendum)**: in
  the alias case both conjuncts fail (equal and not null; one instance held), so Silicon reports two raw errors at the one line, and the case now lists the
  expectation twice (the emitted `.vpr` header has two `// expect: error assert:assertion.false @ L97` lines). **Unverified; the test-mutator's first run decides it** and
  may correct it with the reason beside it. The two-nulls-one-held case expects one error (the pair conjunct holds, `d == null`). Descriptions and the header comments
  of the cases updated; `seqb_pair_two_nulls_back_edge_leak_rows` has exact text checks: the combined assertion exactly twice, and `assert (d != e) || (d == null)`
  and `assert d != e` (the old separate rows) absent.
- Vacuity twins (consequence 3): none of my cases continues past a failed row.

## Proof
- `build/cerastes-vir-selftest build/m4.5f3/s2/il-analyst/st5`: "4384 lowering cases written ..., 1086 rejection cases checked, 0 problems"; `diff -rq base/selftest st5`: only `Only in ...st5: seqb_*`.
- `regen_vpr.py --out il-analyst/regen4 -j 4`: 10302 expected, written, 0 missing (96 s); `vprdiff.py base/vpr regen4`: 10164 identical, 10 differences, all F3
  (`pred_loop_pair`, `pred_loop_pair_alias`, `pred_loop_back_edge_two_chunks_dropped`, `pred_loop_pair_back_edge` x 2 modes; `pred_loop_pair_two_nulls` x 2 only in base, retired); 130 only in new (new tests).
- `scripts/format.sh --check`: 119 files conform.
- Not run: Silicon, `lint_viper.py`, `run_tests.py`. The lint's counted-held-row rules (`CountedHeldRowTests`, the lint-owner's) see a changed line shape: `assert ((a != b) || (a == null)) && (perm(P(b)) >= ((a == b) ? (2 * write) : write))` [I: tell the lint-owner].
Files changed this run: `src/vir/lower.cpp`, `src/viper/selftest_cases62.inc`. Scratch: `il-analyst/{st5,regen4,regen4.log}`.
