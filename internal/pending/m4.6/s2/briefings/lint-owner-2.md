# lint-owner (a fresh test-mutator instance), M4.6 session 2: Part B's lint proof (record 0075 item 18)

Read first: `build/m4.6/s2/briefings/common.md`; `part-b-common.md`; your predecessor's report
`build/m4.6/s2/lint-owner-report-1.md` and state `build/m4.6/s2/lint-owner-state.md` (rules B1 to B7 are written in
`scripts/lint_viper.py`; the staged token entry `build/m4.6/s2/lint-owner/commit2/allowed-exists.patch`; the
expected adjustments at the proof). Role name `lint-owner-2`: report `build/m4.6/s2/lint-owner-2-report-1.md`, state
`build/m4.6/s2/lint-owner-2-state.md`. **Your files:** `scripts/lint_viper.py`, `scripts/viper_tokens/`, their
tests and testdata, `scripts/lint_mutate.py` and its test. **Share: 1 verifier run; every lint with
`CERASTES_JOBS=1`.**

The encoder's real output exists now: Part B's regeneration on the frozen build b1 is `build/m4.6/s2/b1/vpr` (11029
programs, 162 of them `str_*`) and its VIR self-test `build/m4.6/s2/b1/selftest`. Do:
1. Apply the staged token entry to the working tree (`git apply build/m4.6/s2/lint-owner/commit2/allowed-exists.patch`).
2. `CERASTES_JOBS=1 python3 scripts/lint_viper.py build/m4.6/s2/b1/vpr` and over `build/m4.6/s2/b1/selftest/*.vpr`,
   then the token-corpus test with `CERASTES_TOKEN_CORPUS=build/m4.6/s2/b1/vpr:build/m4.6/s2/b1/selftest` (the commands
   are in `internal/pending/m4.6/s1/lint-owner-report-1.md` §1). Every problem is either an emitter text your rules
   did not expect (adjust the rule, positive identification kept, its battery and tests updated) or a real defect of
   the emitter (report it at once in your state file with the program and line: do not widen a rule to pass it).
   Expected: 0 problems in both, the corpus test passing.
3. Replace the fixtures `scripts/testdata/part_s/str_calls.vpr` and `str_owned.vpr` (and maps) with the emitter's own
   text for matching `str_*` tests from `b1/vpr`, and rerun `test_lint_viper.py` (whole), `test_lint_mutate.py`,
   `test_viper_tokens.py`.
4. The lint over the base (`build/m4.6/s2/base/vpr`) stays clean (your predecessor ran it: rerun only if a rule
   changed in a way that could touch an existing program).
Report outcome first: each command, exit, counts; every rule change with its reason. Audit BL (an auditor
hand-writing Viper to pass your rules with an `exists`, a second `str_fz` or a ghost the encoder never writes) follows
your report. If your context passes about 330k tokens, write the state file and hand back.
