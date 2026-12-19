# test-mutator-m report 6 (frozen/m2)

Outcome: all pass on frozen/m2 [R: `$S/test-mutator-m/run3.out`, wrapper rt2.py + env-m2.sh]. 69 runs: 67 passed, 2 failed in the first run (the new `main_args_global_noreads.c`, both modes), then 2 of 2 passed after the correction below. `--check-headers`: 65 of 65 ok (all `main_args_*` tests). No process left.
- (1) `negative/main_args_reject_decreases.c`: expect corrected `contract_on_main` -> `rejected cerastes-unsupported_expression @ L9` (both modes), reason in the header (FIRST-RUN CORRECTION, question 160: the tag was a guess); PASS.
- (2) New pins, each home M8, PASS on m2 (probed first, tags and lines as registered):
  - negative/main_args_reject_marker_fn.c (`CERASTES_OWNING int main(int, char **)`, e10): `rejected cerastes-unsupported_declaration @ L9`.
  - negative/main_args_reject_bound_proto.c (h01): `rejected cerastes-unsupported_declaration @ L10` (prototype) and `rejected cerastes-array_parameter_mismatch @ L12` (definition): the grammar allows both `rejected` lines, no problem.
  - negative/main_args_reject_bound_proto_two.c (h02): `unsupported_declaration @ L11` (second prototype), `array_parameter_mismatch @ L13` (definition).
- (3) The optional twin: negative/main_args_global_noreads.c (twin main_args_global_reload.c): a non-entry function reads the `char *` global `saved` without `reads(saved)`. Registered `permission` + `lifetime` @ L13; the run printed only `permission`, so the `lifetime` expect line was removed (first-run correction, reason in the header); PASS.
- (4) Also run on m2 and PASS: main_args_reject_marker.c (unchanged tag and line), main_args_struct_reload.c, negative/main_args_struct_freed.c, and 10 earlier files (count, local, step, unnamed, global_reload, local_read_chars, pass_load, cmp_heap, use_freed, reject_predicate_loop, reject_ensures_argv, register).
Totals now: 65 `main_args_*` tests (14 positives, 51 negative) + 3 fixtures. The 3 fixtures embed frozen/m's Viper (m2 changes no lowering per edg-backend-m2 report; I did not regenerate or re-run them on m2).
