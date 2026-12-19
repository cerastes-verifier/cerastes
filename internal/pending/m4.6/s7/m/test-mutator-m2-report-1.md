# test-mutator-m2 report 1 (M4.6 session 7, re-read M2 should-fix 1 and 2)

Outcome: three new must-fail tests, all pass on frozen/m3 (both modes); no existing file touched; no process left.

Files (tests/memory/negative/), each `rejected` in c23 and c++20, twin tests/memory/main_args_count.c:
- main_args_reject_decreases_proto.c: measure on the prototype (L9), definition at L11. [R] frozen/m: backstop unsupported_expression @ L11; frozen/m2: encoder unsupported_expression @ L9 (probe of $S/auditor-m2/p/a2_proto.c). Registered `rejected cerastes-unsupported_expression @ L9` before the run. PASS on m2 and m3.
- main_args_reject_decreases_own_line.c: measure on its own line after the declarator (L10), declaration L9. It DIFFERS from the sibling: [R] frozen/m: L9 (backstop); frozen/m2: L10 (clause). Registered L10. PASS on m2 and m3. (One measure, not a4_two's two: the two-clause form only adds a second error at the next line; the line distinction is the same.)
- main_args_reject_ensures_argv_deep.c: `ensures` under 99 `!` naming `argv` (from d3_deep99.c), clause L10, declaration L9. Registered `rejected cerastes-unsupported_annotation @ L10` before any run. [R] frozen/m2 c23: FAIL as expected (unexpected `unsupported_expression` @ L9: the backstop's text; missing the L10 refusal). frozen/m3: PASS both modes.
  Finding: the c++20 run PASSES on frozen/m2 already [R: run_tests output; probes deep60/99/150.cpp under $S/test-mutator-m2/, each refused at L4 with the `ensures` text on m2]. So the deep defect was C-mode only; the pin discriminates m2 from m3 in the c23 run only. Header says so (a comment edit of my own new file; the expect line is unchanged).

Runs [R, wrapper $S/test-mutator-m2/rt-m3.py + env-m3.sh -> frozen/m3, -j 4]: 3 new files + 10 sampled main_args_* (sample.txt: reject_requires, struct_reload, array_form_store, pass_load, cmp_local, count_vacuity, cmp_plus_one, array_form, step, free_string): 42 passed, 0 failed (native-ok clang 6, GCC 6). `--check-headers` on the 3 new files: 3 of 3 ok.

Invariant-2 / twins: these are rejection pins; no Viper row is emitted, so no mutation survivor is owed.
No decisions needed. State: $S/test-mutator-m2-state.md.
