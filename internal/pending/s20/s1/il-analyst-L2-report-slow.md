# il-analyst-L2: the slow case `fqm_old_two_types_outside` — the added row is triggered by the value read alone

**Outcome (corrected; `c2`).** The two-set text this report first proposed (`trig_two`, `{ slot } { slot.v_T }`) did NOT land: it answers this case, but `negative/forall_struct_old_loop_pairs_wrong.c` (C23) went from 87 s to 263 s with it (92 -> 296 s in edg-backend's report 4), past the limit fixed beforehand. What landed is `{ slot.v_T }` ALONE on the same added rows (edg-backend's report 4: 1396 runs, no verdict changed, no file past the limit; this case 94 to 100 s default seed, 91 to 97 s randomized). Sections 1 to 4 below are the measurements made with the two-set text.

## 1, 2. The slow case on hand texts (lane clang4, 8 jobs, limit 400 s; 4 `permission` errors everywhere it answers) [R: `il-analyst-L2/slow/t1.tsv`, `t2.tsv`, `seeds-out/table.tsv` on the lane]
| text | default seed | `--proverRandomizeSeeds` |
|---|---|---|
| base | 88, 110, 109 s | 129, 108 s, one not measured |
| r2 | not measured x3 (400 s; t2.tsv two, seeds run 01) | 118, 120, 117 s |
| trig_two | 91, 80, 82 s | 94, 99, 88 s |
| after_user | 137, 132, 132 s | 117, 130 s, one not measured |
Single runs (t1.tsv), all the same four errors: trig_field 66, trig_old 90, bounds_idx 98, guard_flag 96, diag_distinct 88, diag_assume_only (the line only assumed at the body's start) 95, after_user 100. So neither the line's cost as a fact nor its bounds or aliasing is the matter: nearly every change to the text cures it; the base is itself heavy-tailed here (one seed run unanswered).

## Is it this case alone? Yes among the self-test texts [R]
- r2, the 34 changed `fqm_old_*`/`fqm_loop_*` texts, base beside (`t2.tsv`): every verdict and time as the base's (8 to 60 s), except this case.
- trig_two over ALL 115 self-test texts that differ from the base (`t3.tsv`; base and r1 from `t-r/st-*.tsv`): every verdict r1's; against the base the one difference is the approved flip `e1e2c1_loop_values_lost_same_field_fail` (errors -> ok). No text past 1.5 times the base or 10 s more. Totals 1417 s base, 1337 s now; the slow case 83 s (base 112).

## 3. The winner in the tool [R: `slow/v-t2.tsv`, 92 programs x C23 and C++20, frozen/t2]
T-R's programs, `t-r/g/`, the four pins, the ten loop tests: verdicts as r2's except the two that item 3 A as filed changes (`R_static_local`, `G_elem_store_loses_local`: now verified). No program slower than 1.5 times or 10 s over the base's time of T-R. 146 rows with a base time: 1261 s base, 1274 s now. My four wrong twins of the two fail at their line with `check`.

## 4. Hard wrong programs in C (`il-analyst-L2/wrong/`: W1 a clause one element past the other range, `owns_range`; W2 the same with `reads_range`; W3 a false clause on the other range; W4 three `int` members) [R]
All reported at line 14 with the right category, never "verified", but SLOW: W1 85/127 s, W2 90/139 s, W3 61/85 s, W4 235/440 s (C++20/C23, t2). The base is as slow or slower, so they are hard programs, not the row's (runs `verify-030159`, `verify-030230`; `--timeout` 600 s):

| program | base C++20 / C23 | r2's text C++20 / C23 | two triggers C++20 / C23 | read alone, landed (report 4) C++20 / C23 |
|---|---|---|---|---|
| W1 | 151 / not measured (600) | 161 / 202 | 85 / 127 | 83 / 127 |
| W2 | 122 / 199 | 131 / 202 | 90 / 139 | 87 / 143 |
| W3 | 53 / 86 | 53 / 86 | 61 / 85 | 63 / 86 |
| W4 | not measured / not measured | not measured / not measured | 235 / 440 | 254 / 455 |

The last column is the median of 3 default-seed runs of a later batch (base in that batch: W1 153 / NM, W2 116 / 198, W3 54 / 91, W4 NM / NM); Audit V's table (`auditor-report-2.md`) agrees for c2a. Columns from different batches, loaded box.

## The change, and how the code tells the two texts apart [R]
`ap_quant`/`rp_quant` take `bool by_read` (default false): the trigger set is `{slot}` and, with it, `{cell_value(slot, element)}` instead (one helper, `row_triggers`). It is set at the two places the value row is pushed, only where the base pushed none:
- array place: `!ap.reach && !(const_leaf && !unsaid) && writes.fields.count(cmp) != 0` (the base's reach: same by-object parts, so a new-unreached place was base-reached exactly when the field is written);
- range place: `!rp.reach && rp.owns && !(const_leaf && !unsaid) && (fields.count(cmp) || !globals.empty() || !gleaves.empty())` (the base's formula).
So no line the base emits changes: of the 6216 self-test cases the same 115 differ from the base as before, and against item-3-A-without-it (c1) 97 differ, each only by the trigger of the added row (counted with the two-set text) (95 by a line regex, `e1e2c1_owning_loop{,_vacuity}` read by eye: the same line under a guard).
Scalar rows have no quantifier. **Rule D's line** is never a base line: its builder (il-analyst-D, Part 3) should pass `by_read = true` — one text for both; no matching loop is possible (instantiating at `k` makes the read at the same `k` only).

## Owed outside my files
1. The lint (`lint_viper.py`, `_loop_conjunct` or its trigger match) must accept the read as the trigger, on `values` rows only.
2. `tools/unkeep.py` (edg-backend's): the added line carries the read as its trigger.
3. The record needs no rule change (items 3 to 5 fix no trigger); a line in "As built" and the questions log, if you want one.

## Not done / limits
- The reason r2's text is unlucky is not established [I].
- The timings were taken on a loaded box (load 36 to 150 of 172).
