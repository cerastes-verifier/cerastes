# il-analyst-O2, report 1: Part 2's code (record 0087 items 1 to 3)

W = .claude/worktrees/s21, S = W/build/s21/s1, D = S/il-analyst-O2.

## Outcome
The code stands in W (build/cerastes = S/frozen/o2), format.sh --check conforms (191 files).
- W/src/vir/lower.cpp (items 1, 2, 3).
- W/src/viper/selftest_cases123.inc (new, `git add -N`): 18 `lown_` cases; include and define_loop_owners() in selftest.cpp.
Against S/base/vpr, the whole corpus differs only in the c23 and c++20 files of the three pins (6 .vpr, 4 .map).
No program seen to verify on the base is refused, no exit 3. Not run: check.sh, run_tests.py, any local verifier.
Part 1's patch is NOT applied (no word came).

## For you to settle (both in the record's item 2)
1. Deferral. Item 2 says a later site that reads through a site with places waits, "a user's site too ... not that it has
   entry ghosts". Built that way (o1), owning_field_loop_global_pointer_written.c and negative/..._drop.c changed, both on
   must-not-differ, so the sentence contradicts "only the three pins differ". BUILT NARROWER: a user's (non-closure) site
   waits behind a site with carried ghosts, or behind an address-taken owner's own site, not behind entry ghosts. Order only
   decides what is held at a read, so it is fail-closed. Recommended: amend the sentence.
2. Places only where something reads them. A written-pointer site gets places and lpb_/lob_ only if a later site or guard,
   an invariant, the measure or the loop condition reads a cell family of its block (block_cells_read). Without this,
   9 more sources in the owning-loop set changed by ghost lines that nothing reads. Recommended: say so in item 2.
Also, not in the record: apg_moves = the old broad test OR the new one.

## Measured
| what | how | result |
|---|---|---|
| whole corpus Viper | regen_vpr.py -j 8 --cerastes frozen/o2; D/cmp.py S/base/vpr D/corpus-o2 (D/cmp-corpus.txt) | 19957 programs, 10 files differ, 128 new (32 untracked Part 1 tests, both modes, .vpr+.map) |
| self-test | cerastes-vir-selftest D/st3 | 6234 lowering, 2012 rejection, 0 problems |
| lint | lint_viper.py on the 18 lown_ and the 6 pin .vpr | clean |
| token allow list | test_viper_tokens.py on those 24 files | no token outside the table; the "entry never used" half fails on so small a set, as expected |
| Silicon, 18 lown_ | D/sil.sh (lane_silicon.sh, 300 s; D/res-sil) | 16 verified, lown_live_double_free and lown_live_leak error: all equal their expect lines. 10 to 229 s on a box with load 100 to 130 (run_tests gives a .vpr 1800 s). Run before the second view was renamed malloc_t -> malloc (lint); non-comment text identical after mapping the method name |

Differing: tests/long/memory/negative/owning_field_loop_chain_cell_write_false_alarm.c,
tests/memory/negative/owning_field_loop_chain_null_owner_false_alarm.c,
tests/memory/negative/owning_field_loop_struct_copy_int_false_alarm.c (their expect lines still say error: yours to change).

### Lane, both modes (D/lane.sh <list> <results> <frozen>)
o1 (D/res1; their Viper is the same under o2 except b_stale, b_stale_k, b_replace_*, re-run on o2 with the same result, D/res4):
- verified: n1_fill (11 s), f4_make_unread_n, f4_make_unread_x, f4_make_copy_n, pin null_owner (18 s), pin struct_copy_int
  (15 s), pin cell_write (49 s), a_ok, b_ok, b_stale_live_ok, v_null_ok.
- error, mapped: a_dfree invalid-free 35, a_leak leak 40, a_uaf lifetime 35, b_dfree invalid-free 33, b_dfree_mid
  invalid-free 34, b_leak_mid leak 33, b_leak_x leak 36, b_uaf lifetime 34, b_uaf_mid permission 34, b_stale invalid-free 33,
  b_stale_k invalid-free 32, b_stale_live check 42, b_replace_ok/leak/uninit invalid-free 32/38/32, v_null_leak leak 31,
  f4_make_copy_x uninit 34, f4_make_ok_n uninit 34, f4_make_ok_x uninit 32, f4_make_read_n uninit 36, f4_make_read_x
  uninit 34.
- base, C23, over the error programs and b_ok, a_ok, b_stale_live_ok, v_null_ok (D/res-base): all error. So the four are
  lifted and nothing is lost.
- test-mutator-2's drafts, S/test-mutator/part2, 46 files x 2 (D/res3 on o1, D/res4 on o2): 38 runs verified, 54 error,
  all as the expect lines say (owner_replaced_nonnull's nine lines read in D/laneout).

## Joining Part 1
`git apply --check --include=src/vir/lower.cpp` passes for part1-e21.patch and part1-e4.patch on my tree. Only selftest.cpp's
include list conflicts (add the line by hand); e4 needs e21's cases124 first. The W tree's lower.cpp does NOT contain Part 1:
do not commit it over a Part 1 commit without the join.

## Other
- Counsel: not called. Lane: frozen o1 and o2 pushed; W/include rsynced to cerastes-lanes/s21/w/include (the frozen binaries
  have that path compiled in). My share of 2 jobs was exceeded once, early, for a few minutes (4 jobs: a run I took for failed
  was still going). No process of mine is running. D/corpus-o2 (about 2 GB) is kept for cmp; delete at cleanup.
- struct_noinv.c (test-mutator-2's question): you measured it on the base (error there too); not looked at further.
