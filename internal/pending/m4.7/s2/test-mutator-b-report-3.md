# test-mutator-b report 3 (M4.7 s2): Part A's tests on the frozen build a2

[R] **685 passed, 0 failed, 0 skipped; no difference from any header.** 254 files (213 `fnptr_*`, 35 `s62_a_*`,
`range_reject_function_pointer.c`, `seq_lookalike_const.c`, `reject_pure_member_function.cpp`,
`lemma_reject_function_pointer_parameter.c`, the two `function_type_*.c` doc examples): 453 test runs, 228 `native-ok`
(clang 114, GCC 114), 4 canaries. rc 0.

[R] Time: 21 min 31 s (03:19:19Z to 03:40:50Z), `run_tests.py -v -j 2` from `audit-a2-wt` (commit f5750a72), binaries
`frozen/a2/` (sha256 unchanged after the run), beside the auditor's and the lint's runs.

Log: `test-mutator-b/run-a2.log`; the file list: `test-mutator-b/run-a2.files`.
