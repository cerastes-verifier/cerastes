# test-mutator-b, report 3: the mutation lane of Part B1 (M4.7 s7)

`S` = `/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.7/build/m4.7/s7`. [R] = run or read this session, [I] = inferred.

## Outcome
- **Run in full: 19 must-fail tests with a loop row at an expected line, 178 mutants, 19 of 19 unmutated files give their header's errors** (3 jobs, about 16 minutes of the 60) [R: `test-mutator-b/lane.jsonl`, `lane2.jsonl`].
- **Two rows had no killer; each has a new twin now**, both passing in both modes on frozen `b1f` (4 of 4) [R]:
  - `pred_addr_loop_entry_unfolded.c` (`permission @ L72`): the held row over the cell at the **loop entry** (8 of 8 survived before).
  - `pred_addr_loop_filter_back_alias.c` (`permission @ L79`): the **counted row at the back edge**.
- **B1 is now 67 files** (16 + 51), three `DELETE.txt` lines; headers ok (13120) [R].
- Viper: the driver of frozen `b1c` with the front end of `b1f` (the checkout's `env.sh` wins over the inherited variable); the two differ by Audit B1's refusal fix only [I]. Judged by the count of distinct messages per (category, line), as the harness does; `viper_mutate.py`'s own set comparison cannot see one of two errors at a line go (`lane.py`, as in session 6).

## Item 23's rows
| row | dropped | killed by | no killer: why |
|---|---|---|---|
| framing of the instance's argument (new; entry and back edge) | survives in all 18 | **no program** | the separation row right after it reads the cell, so it fails at the same line with the same category: dropped from `refold_kept_cell`, Silicon reports the separation row's text with "insufficient permission to access v_head" [R]. Only the message differs: redundant for the verdict |
| separation (new; entry and back edge) | survives in all 22 | **no program**: it never fails alone (record item 23) | the hand-made state `tests/viper-smoke/loop_cell_separation_fail.vpr` holds it (il-analyst-b) |
| held instance over the cell, entry | killed | `entry_unfolded` (new) | - |
| held instance over the cell, back edge | killed | `build_null_nofold`, `refold_no_fold` | - |
| counted beside a plain holder, entry | killed | `filter_alias` | - |
| counted, back edge | killed | `filter_back_alias` (new; also its second conjunct) | the first conjunct, `v_cur != c \|\| c == null`: no program, as session 6 found for this row (the second fails wherever it does) |
| liveness of the unit, entry and back edge | survives | **no program** [I] | no state holds the instance over the cell's value without that block's liveness cell, so the held row always reports first; an existing row of 0070, not new |
| leak rows at the back edge (the exemption is the cell's value) | 4 killed | `build_null_dropped`, `filter_drop_out`, `inner_local_kept`, `pop_no_free` | the other survivors are leak kinds no B1 twin raises (owners, tokens of other predicates): 0070's rows, unchanged [I] |
| the carried cell's "ends without the permission it began with" (record 0038) | survives | - | not new; the framing row after it reports at the same place [I] |

`guard-true` mutants (which make a row stricter) are killed wherever the twin's value is null and say nothing about a dropped row.

## Not run
The lane over the positives (they have no expected line), over B2 (no final set yet) and over the `check` form of question 830 (it emits no row of its own, only the existing getter framing [I]).
