# mutator-lane report 1: mutation lane over the must-fail tests of Commits 3 and 4 (frozen o2, c23)

Files under `S/mutator-lane/`. No tree file changed (only the copy to `internal/pending/m4.5e3/s3/lane/`). No counsel call. 2 verifier runs at most. Driver and provers stopped; no process of mine left.

## Gaps first
No wrong program was found to verify with the encoder as it is. The items below are about which lost rows no test would notice.
1. **Loop, framing rows of the ENTRY run** (member read): no must-fail of the files run notices them (0 killed; every single-row drop survives). The `scripts/lint_viper.py` (6094e5c78656) refuses the drop, so for this shape it is a twin gap and not an unguarded row. Not a listed limit of 0082 item 11. Lint-ACCEPTED single entry rows exist only in loop_binder_free:125 (listed limit) and in old_loop_wrong 90, 203, 448 and old_loop_state_wrong 328 (an entry-value framing row of the same text stands beside them; item 3).
   Smallest must-fail, BUILT AND RUN (`cand/entry_past.c`): `expect: error permission @ <invariant line>`; dropping the entry pair (v and d rows) makes it VERIFY; dropping the end pair leaves the error.
   `struct P {int x; int y;};  pure x_any(k,p,m) = !(0<=k&&k<m) || p[k].x == p[k].x;`
   `void entry_past(const struct P *p) REQUIRES(reads_range(p,2)) ENSURES(reads_range(p,2)) { int i = 0; INVARIANT(0<=i && i<=1 && cerastes_forall(x_any, p, 3 - i)) DECREASES(1 - i) while (i < 1) { i = i + 1; } }`
   Caveat: loop_sites_wrong (5 of 25 run), loop_cell_and_range_wrong, loop_member_false_alarm, loop_search_wrong (not run) might catch it.
2. **Check, "a callee may have kept its object" rows, per leaf** (about 100 single-row survivors, 33 of them lint-accepted; 0 killed): single rows are redundant by construction (v_T and d_T give one report; leaf y's report replaces leaf x's on the same line). The lint accepts a dropped VALUE `wildcard` row (known limit, item 11) and refuses a dropped `d` row. That `check_wrong.kept` catches ALL four going is inferred, not run.
   Per-leaf twin, BUILT AND RUN (`cand/kept_y.c`): `take_int(int *p) REQUIRES(owns(*p));` then `struct P v[2]={{0,1},{1,2}}; take_int(&v[1].y); CHECK(cerastes_forall(x_le_y, v, 2));` -> `permission @ CHECK`; dropping y's pair turns it into `uninitialized`. A nicety, not a soundness gap.
3. **Commit 4, entry-value framing rows ("no range of the function's requires owns")**: covered only as a set of both runs, by `old_loop_state_wrong` L148 `raised_count` (RUN: both dropped -> verified; entry alone or end alone -> same report). No twin pins one run alone; the lint refuses each drop. No separate must-fail built.
4. **Overflow obligations under a member read in a loop** (loop_leaves_wrong L249/L251 rows, check_second_read, pairs_wrong): survivors on passing rows; the older obligation kind (record 0061 item 12), not in item 4's list; forall_quotient_overflow was not run. Owed to M4.8's list unless a twin is wanted.

## Covered or known (read)
| row kind (new with Commits 3, 4) | verdict |
|---|---|
| loop framing, end run | killed (loop_unframed) |
| loop flag line | killed (fill_wrong, leaves_wrong) |
| loop bound line (named array) | RUN: dropping it loses loop_outside's `out-of-bounds @ L25` |
| entry-value flag lines (never_initialized) | RUN: both dropped -> verified, so the twin catches the pair; single rows redundant |
| binder-free `q->y` framing row (loop_binder_free) | listed limit, item 11, carrier there |
| check bound rows | killed (check_wrong `past`, check_reach_wrong); survivors are passing sites |
| check flag rows; check fact; invariant-entry/preserved clauses | killed |
| check null and liveness rows | listed limit, item 11; ptr_spec_check_offset_forall_frame_wrong expects them for scalars (not run) |
| check value `wildcard` rows | listed limit, item 11 |
| exhale at scope end; "returns without owning" exit rows | older shapes, not this session's |

## Done against queued (drop classes, rows at expected C lines; bound-widened and guard-true: 1830 queued, NONE run)
| file (`forall_struct_` omitted) | tool | run | left out (dead, exhale, raised assert) | not run | killed | survive | invalid |
|---|---|---|---|---|---|---|---|
| loop_touch_wrong | 21 | 21 | 0 | 0 | 8 | 13 | 0 |
| loop_unframed | 15 | 15 | 0 | 0 | 2 | 13 | 0 |
| loop_fill_wrong | 26 | 16 | 9 | 1 | 6 | 9 | 1 |
| check_wrong | 151 | 99 | 52 | 0 | 7 | 92 | 0 |
| check_reach_wrong | 116 | 92 | 24 | 0 | 2 | 90 | 0 |
| loop_leaves_wrong | 49 | 32 | 6 | 11 | 5 | 26 | 1 |
| reads_apart | 42 | 10 | 24 | 8 | 0 | 10 | 0 |
| loop_global_unheld | 16 | 11 | 0 | 5 | 0 | 11 | 0 |
| loop_main_global_wrong | 12 | 6 | 0 | 6 | 2 | 4 | 0 |
| loop_sites_wrong | 25 | 5 | 0 | 20 | 0 | 5 | 0 |
| check_alias_wrong | 31 | 9 | 10 | 12 | 1 | 8 | 0 |
| check_code_wrong | 13 | 11 | 2 | 0 | 2 | 9 | 0 |
| check_guard_false_alarm | 23 | 9 | 14 | 0 | 1 | 8 | 0 |
| check_second_read | 44 | 12 | 24 | 8 | 0 | 12 | 0 |
| const_local_wrong | 50 | 11 | 34 | 5 | 2 | 9 | 0 |
| loop_binder_free | 8 | 2 | 0 | 6 | 0 | 2 | 0 |
| loop_binder_free_unwritten, cell_and_range, member_false_alarm, outside, search_wrong, scalar_reach_past, quotient_overflow | 83 | 0 | 21 | 62 | 0 | 0 | 0 |
| old_loop_wrong | 52 | 22 | 0 | 30 | 3 | 17 | 2 |
| old_loop_state_wrong | 78 | 15 | 0 | 63 | 2 | 13 | 0 |
| old_loop_pairs_wrong | 18 | 10 | 0 | 8 | 2 | 8 | 0 |
| total | 873 | 408 | 230 | 235 | 45 | 359 | 4 |
loop_reject has no Viper (front-end rejection). "killed" includes 11 clause drops that only ADD an error (`new`). Invalid: 300 s timeouts (old_loop_wrong's pruned base among them).

## How it was read; limits
- `driver2/3/4.py` run viper_mutate's own mutants and verdicts, but with the bodies of the other methods removed (`trivial` = a check dropped in a method with no error, not run). From driver3: one mutant per (file, row family, leaf) first.
- `S/base/` (the pre-part corpus) DISAPPEARED between about 21:08 and 21:13 NY, not by me. The `new` field of records after that is wrong; newness above is read from the map's message.
- Families by map message and position (`fam.py`); "killed elsewhere" is by family, not by identical row. Lint on each surviving row without the pruning (`lint_drop.py`, `lint/verdicts.tsv`: 220 refused, 110 clean; exhale rows not linted).
- To go on: `python3 S/mutator-lane/driver4.py <seconds>` (through memrun, `. S/frozen/o2/env.sh`), it skips what `mut/*.jsonl` holds; the pruned-run and weakening queue remain.

## Added after the report
- **S/base** was removed by the orchestrator's cleanup while the driver read it. It touched NO count of the table above (run, killed, survive, invalid, not run): only the order of the queue after 21:13 NY (every drop row ranked as new, every weakening row likewise, which were not run) and the `new` field of `mut/all.jsonl` (388 of 388 records say new; those written by driver3/4 say so whatever the row). Do not use that field.
- **Landed** `tests/memory/negative/forall_struct_loop_entry_unframed.c` (`git add -N`): `entry_past` (`permission @ L31`) and `kept_y` (`permission @ L46`). Run: both modes PASS on S/frozen/o2; lint of the 2 emitted files clean; `--check-headers` 15188 of 15188. On the file's own Viper, both modes, dropping the 2 framing rows before the loop leaves only `kept_y`'s error: `entry_past` verifies. Count pins and floors not looked at.
