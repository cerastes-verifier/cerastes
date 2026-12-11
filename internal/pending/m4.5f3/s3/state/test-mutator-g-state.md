# test-mutator-g state (M4.5f3 s3, Part G)
Task 1 and 2 done; report 1 written (test-mutator-g-report-1.md). Next: Task 3 on the orchestrator's word. No process running.
Report 2 written (pre-registered tests for Audit G: sq_in, if constexpr selected, preprocessor channel with placeholder tag). Not run. Next: Task 3 when g2 exists.
Report 3 written. Next: g3 run of everything new + full test_run_tests.py on g3; d01/d01b wait on harness decision; Task 3 after Audit G2.
Report 4 written (-D in verify-options + pp_cmdline pins). Waiting for g3.
Report 5 written. Owed on g4: run_tests -j5 over files3.txt + 3 pp_paste_name_*, then full test_run_tests.py. Task 3 after Audit G3.
Report 6 written. Owed on g5: files4.txt + pp_invalid_paste_{pragma,counter}.c + pp_has_attr_pragma.cpp, then full test_run_tests.py.
Report 7 written: g5 run clean (621 pass; full self-test 1332 OK skipped=1). Next: Task 3 on the orchestrator's word.
Addendum to report 7: Audit G5 pins written (pp_vaopt_raw_pragma.cpp, pp_raw_string_harmless.cpp, pp_gnu_comma_paste{,_precondition}.c). Owed on g6.
Task 3 started: private vpr dir mut/vpr (copied from build/vpr of g5 run), tests mut/tests.txt (27 error tests). Next: viper_mutate.py --jobs 5 --out mut/res.jsonl; then hand weakenings.
Task 3: viper_mutate done (165 mutants, res.jsonl, owed.md: 26 NEW unkilled groups). Now hand weakenings via mut/hand.py + analysis; add twins ghost_getter_check_wrong.c, ghost_loop_havoc_check.c if needed. Report 8 compact.
Report 8 written (Task 3 done; 3 new twins). Owed on g6: files5 + 4 G5 pins + pp_gnu_comma_paste_precondition + 3 mutation-lane tests, then full test_run_tests.py.
