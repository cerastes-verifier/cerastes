# test-mutator-663b (M4.6 session 9): the runs of question 663's tests on the rule's binary

Read first: `$S/briefings/common.md` (S = `$W/build/m4.6/s9`). Role `test-mutator-663b` (replaces test-mutator-663,
whose files these are): report `$S/test-mutator-663b-report-<k>.md`, state `$S/test-mutator-663b-state.md`, scratch
`$S/test-mutator-663b/`. Read `$S/test-mutator-663-state.md` and its reports `-report-1.md` to `-report-3.md` first.
**Machine share: 6 verifier runs** (the runner at `-j 4`, then the mutation lane at 2 while nothing else of yours runs).
**You are the session's one `run_tests.py` runner: permission given.** Binary: `$S/frozen/p2/` (wait for its README).

**Your files:** the `trusted_ptr_cmp_*` and `reject_trusted_ptr_cmp_*` tests under `tests/memory/` and
`tests/memory/negative/`, and the two rewritten tests `tests/memory/old_loop_entry_given_plain.c`,
`tests/memory/negative/old_loop_entry_given_equal.c` (their `expect:` lines are settled: no change). Nothing else.

**Runs (each timed; logs under your scratch):**
1. `python3 $S/tools/wrap_run_tests.py $S/frozen/p2 -j 4 <files>` over every new and rewritten 663 file **and** the
   existing tests the rule must keep: `tests/memory/owning_field_bodiless_chain.c`,
   `tests/memory/not_invalidating_bodiless_chain.c` and its negative `_vacuity` twin,
   `tests/memory/negative/ptr_spec_result_add_bound_wrong.c`, `tests/memory/ptr_spec_result_add.c`,
   `tests/memory/ptr_spec_result_order.c` and its twin `negative/ptr_spec_diff_no_order.c`,
   `tests/vlibc/vlibc_alloc_pick.c`, `tests/memory/restrict_body_callee_pointer.c`, `restrict_body_callee_arg.c`, every
   `tests/memory/*bodiless*` and `tests/memory/negative/*bodiless*` test, and the doc example
   `doc/modules/ROOT/examples/memory/pointer_arithmetic_contract_error.c` (all must keep their expectations).
2. The new VIR self-test cases of `src/viper/selftest_cases73.inc` (their `.vpr` files in the self-test output that
   il-analyst-663b names in `$S/il-analyst-663b-report-1.md`; if it does not, run `$S/frozen/p2/cerastes-vir-selftest
   $S/test-mutator-663b/st` — the output directory as its ONLY argument, never `--help` — and take the cases of that
   file) through the same wrapper: every error Silicon reports compared with the case's expectation, not only the first.
3. `scripts/viper_mutate.py` on the new must-fail twins, its own `--vpr-dir` under your scratch, at 2.

**Report:** every file, its expectation, its outcome; a pre-registered refusal that VERIFIES on p2 is a STOP (report at
once, change nothing); an existing test that changes outcome is a STOP; a new test's `expect:` line corrected after its
first run only under question 160 (the reason in its header), each listed. Report 1 to `$S/test-mutator-663b-report-1.md`.
