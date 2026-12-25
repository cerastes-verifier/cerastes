# test-mutator-c report 6: re-read 841R (R1), run on frozen/q841d

Outcome: all of Q841 passes on q841d: 51 drafts, `run_tests.py` 118 passed, 0 failed, native-ok clang 15, GCC 15 [R, S/test-mutator-c/q841c.log (the script's log name), run841d.out]. Lint 28 Viper files clean; every probe of the 8 positives fails at its line [R]. Header check from inside tmc-841: 8382 of 8382, planted bad `twin:` caught [R].
New (C++20, `static_header_<name>.cpp`):
| name | expectation | s | q841c front end |
|---|---|---|---|
| typedef_name | verified, native-ok | 5.1 | accepted |
| negative/typedef_name_wrong | error check @ L21 | 4.6 | accepted |
| negative/typeof_name (z2_after) | rejected cerastes-unsupported_annotation @ header L8, L9 (`slot`) | 0.1 | accepted (the hole) |
| negative/alias_name (t1_using) | same, header L8, L9 (`slot`) | 0.1 | accepted (the hole) |
| negative/function_of_alias_type (k8_ufn) | same, header L18 (`tag`) | 0.1 | accepted (the hole) |
- typedef_name names, in contracts, an `inline slot_t slot` and an `inline` function with a `slot_t *` parameter (no `extern`): both accept sides of the rule. Passing the address as a parameter would not reach the linkage test.
- typeof_name leaves out the audit program's unused `void other(void);`.
- typedef_name's probes are in bump, arm and main; the header's `tag` (no `requires`) has none.

## Added after the final read (841R2)
- negative/static_header_enum_typeof_name.cpp (px_enum_typeof): rejected cerastes-unsupported_annotation @ header L9, L10 (`slot`); 1 passed on q841d; q841c accepted it (front end); compiles with gcc and clang; header check 8383 of 8383 with the control caught [R, S/test-mutator-c/enum.log]. It ran alone: Q841 is 52 drafts, 51 of them in report 6's full run.
