# test-mutator report 1 (S20 session 2)
Outcome: the tests of rule D are written and match their expect lines on frozen/e1, both modes; no wrong twin verified. Lane pass NOT run (not told it is free). No counsel calls.
All below [R] unless marked. W = /home/matt/Documents/cerastes/cerastes/.claude/worktrees/s20; no existing expect line changed.
Flip: tests/memory/negative/array_struct_loop_keep_false_alarm.c deleted in the working tree only (to stage); now tests/memory/loop_below_index.c (verified). Comment updated in tests/memory/forall_struct_loop_fill.c (re-run: verified). grep of tests, doc, src, scripts, include: no other mention.
Positives, tests/memory/: loop_below_{index,nest,size_t,unsigned,whole,range,from_zero}.c (all verified).
Negatives, tests/memory/negative/ (all report their one line):
  loop_below_{index_wrong L25, nest_wrong L36, size_t_wrong L22, whole_wrong L23, from_zero_wrong L29, inner_const_store_wrong L30, range_call_wrong L34}.c: check
  loop_below_unsigned_wrap_wrong.c: overflow L23
  loop_below_two_indexes_false_alarm.c: check L24 (pin, false alarm)
  loop_below_owner_beside_false_alarm.c: check L29 (item 9's pin, home M8; reason as you corrected it)
Page example: doc/modules/ROOT/examples/memory/loop_keeps_before_start.c (verified; tag::source[]; no main, like loop_keeps_members.c); twin tests/memory/negative/loop_below_page_wrong.c (starts at 0; postcondition L23).
Corrections after a first run: (1) page_wrong L13 -> L23: a postcondition is reported at the return statement. (2) loop_below_whole.c: main added two unknown results (overflow in main, my bug); now `* 0`; the same edit in loop_below_nest.c before its first run.
Item 9 probes: the same program with a `long` block and no `*q` read VERIFIES in both modes; with an `int` block and no `*q = 4` it is still reported (free alone). Probes in build/s20/s2/test-mutator/probe/.
Checks: run_tests.py --check-headers 16669 of 16669 ok. Native: the 7 loop_below positives with g++-16 -fcontracts at levels 1 and 2 build and exit 0; the page example compiles at both.
Times here, one at a time: 3 to 27 s a file and mode (build/s20/s2/test-mutator/runs.log; script run.sh beside it).
Not done: rt2.py pass on the lane; run_tests.py on the new files; the Viper lint and the mutation run over them.
For you (not my files): internal/notes/s20.md item 3 also asks inner_const_store_wrong as a self-test case (src/viper/selftest_cases122.inc); none of the 16 `loop_below_*` cases in rule-d.patch is it (read in the patch text). m8.md needs item 9's line.
