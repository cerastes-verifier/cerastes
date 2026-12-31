# edg-backend report 3 (edg-backend-2, S20 session 1), 2026-12-30T03:45Z

S = `/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s20/build/s20/s1`. [R] = read in output or code of this session; [I] = inferred.

## Outcome
c2a's whole-tree proof PASSES: every difference from the base is a loop row of the rules and inverts byte for byte. No verdict changes except the four pins. No "not measured". **One finding to decide:** `forall_struct_old_loop_pairs_wrong.c` in C23 is 3.1 times slower than on the base (263 to 269 s against 86 to 87 s, 3 runs each), close to the harness's 300 s per run. The cause is the second trigger set on one added row (section 4).

## 1, 2. Whole-tree proof of `refs/tmp/s20-s1-c2a` (`frozen/c2a`, outputs `S/c2a/`, steps.txt ends ALL) [R]
| What | base | c2a | Result |
|---|---|---|---|
| regeneration `.vpr` + maps | 19893 | 19993 | identical 19711, **restored by unkeep.py 182, failed 0**; only in c2a 100 (the 50 new tests, both modes); only in base 0 |
| self-test files | 6216 | 6216 | identical 6101, **restored 115, failed 0** |
| refusals, record (tags, lines) | 7516 | 7516 | changed 0, none on one side only |
| refusals, raw texts | 7516 | 7516 | differ 0 |
Undone: regeneration 174 added conjuncts + 108 widened guards; self-test 109 + 25.

Changed files by shape (the tool cannot tell rule A from B from C): `S/c2a/cmp/by-shape-vpr.txt`, `by-shape-st.txt` (source, added, widened).
| | added only | widened only | both |
|---|---|---|---|
| test sources (92) | 43 | 45 | 4 |
| self-test cases (115) | 92 | 18 | 5 |

## unkeep.py (S/tools/, `--test` ok) [R]
- An added line is now known by its form alone (two trigger sets, the slot and the value read, the value kept is that one); the base is not asked. The scalar guard is as before (base decides).
- New: a self-test file's header `// expect: .. @ L<n>` lines move with their lines (without this, 115 self-test files would have failed). A rule-D conjunct may have one or two trigger sets.

## 3. Changed tests through Silicon (lane, 12 jobs, `--timeout=600`, `tools/vt.py`, `S/lane/vt-c2a/table.tsv`) [R]
| Group | files | runs | PASS | FAIL | not measured | summed s | max s |
|---|---|---|---|---|---|---|---|
| changed tests | 92 | 182 | 174 | 8 | 0 | 2739 | 268 |
| new tests (extra, not asked) | 50 | 100 | 100 | 0 | 0 | 926 | 26 |
The 8 FAIL are the four pins in both modes, each "expected errors, but the program verified" (the flips). No other verdict or line differs.

Times against the base (only over 60 s, or outcome differs) (`S/lane/vt-base/`, `vt-rep-*/`):
| test, mode | base s | c2a s | outcome |
|---|---|---|---|
| forall_struct_old_loop_pairs_wrong.c c23 (3 runs each, side by side) | 86, 87, 87 | 263, 263, 269 | same errors |
| the same, c++20 | 51, 52, 52 | 54, 54, 55 | same |
| struct_array_loop_cell_store_false_alarm (c23/c++20) | 7 / 7 | 8 / 8 | error -> verified |
| struct_array_loop_store_false_alarm | 12 / 11 | 13 / 13 | error -> verified |
| range_struct_loop_keep_false_alarm | 8 / 8 | 8 / 9 | error -> verified |
| matrix_depth3_loop_reach_false_alarm | 10 / 10 | 11 / 11 | error -> verified |

## 4. The slow one, direct Silicon on hand texts (`S/edg-backend/slow2/`, `t.tsv`, `ro.tsv`; all report the same 2 errors) [R]
| Text of the C23 `.vpr` | seconds |
|---|---|
| base | 99, 95 |
| c2a (two added rows, `{slot} {slot.v_int}`) | 297, 298 |
| both rows with `{slot}` only (item 3 A as filed) | 120, 117 |
| the first added row only (leaf 0), two sets | 98, 98 |
| the second added row only (leaf 1), two sets | 276, 270 |
| both rows with `{slot.v_int}` only | 78, 79, 79 |
So the second added row under the two sets costs it [R]. `{slot.v_int}` alone is il-analyst-L2's `trig_field`, which answered `fqm_old_two_types_outside` in 66 s (one run, `il-analyst-L2/slow/t1.tsv`) [R]; it may be the one form good for both, not measured over the 115 self-test texts or the four pins [I]. It is a choice in `ap_quant`/`rp_quant` (il-analyst-L2's code); unkeep.py's form test would follow in a few lines.

## 5. Tools kept
`internal/pending/s20/tools/`: unkeep.py, lane.sh, lane_run.sh, lane_proof.sh, proof.sh, vt.py, README (shellcheck clean).

Counsel calls: none.
