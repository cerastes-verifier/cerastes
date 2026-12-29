test-mutator-5, Part Q's pins (done 06:09 UTC 2026-12-29)
New (git add -N): tests/memory/range_const_array_main_one_keep.c (verified, native-ok);
tests/memory/negative/range_const_array_main_two_keeps_pin.c (permission @ L31);
tests/memory/negative/range_const_array_main_one_keep_wrong.c (check @ L31).
Pins: lines only: range_const_array_after_keep_pin.c, range_loop_least_const_table_pin.c.
Corrected once after the first run: _wrong.c's category `assertion` -> `check` (not a category); (void)r added to the three new files (native-ok build).
Runs on frozen/p4: q1 (five files, 5 failures, the two faults above), q2 (three new, 14 passed, 0 failed); after-keep and const-table pins passed in q1.
--check-headers 16501/16501 ok; lint_viper (-j 1) clean on q1 (8 files) and q2 (6 files). Not run: self-tests, mutation check.
