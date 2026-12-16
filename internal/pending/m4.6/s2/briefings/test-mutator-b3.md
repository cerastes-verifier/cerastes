# test-mutator (a fresh instance), M4.6 session 2: the final test run of Parts A and B on frozen b3

Read first: `build/m4.6/s2/briefings/common.md`; your predecessor's state file `build/m4.6/s2/test-mutator-b2-state.md`
and report `test-mutator-b2-report-1.md` (the generators, `env.sh`, `rt.py`, the list `not-run.txt` of 47 files written
and not run, the closing twins, the mutation lane and `owed.md`). Role name `test-mutator-b3`: report
`build/m4.6/s2/test-mutator-b3-report-1.md`, state `build/m4.6/s2/test-mutator-b3-state.md`. **Your files:**
`tests/memory/char_*`, `tests/memory/negative/char_*`, `tests/memory/str_*`, `tests/memory/negative/str_*`,
`tests/viper-smoke/memory/s61_a_*`. **Share: 5 verifier runs; you hold the session's one `run_tests.py` runner.**

1. Point your `env.sh` at **`build/m4.6/s2/frozen/b3/bin/`** (sha256 of `cerastes` 7937a836…: Part B with every audit
   fix; Part A's string initializer now decides the character type on EDG's type). Run, each once, `-j 5`, both
   declared modes, **with per-file times** (`rt.py` or `run_tests.py -v`; if the harness prints none, time each
   file's runs yourself): every `tests/memory/char_*` and `negative/char_*` file (Part A: they passed on a2; they must
   pass unchanged on b3 — a Part A file that changes is a STOP, report it), every `str_*` and `negative/str_*` file,
   and `tests/viper-smoke/memory/s61_a_*`. Corrections of NEW (Part B, or the Part A pair you were given) files only
   per question 160, each with its reason in the header and listed.
2. **Times.** A file whose runs take more than about 60 s at `-j 5` is narrowed now (split a caller, as your
   predecessor did for `str_compare_two.c`) or given a timeout line; list each with its time. The one full check runs
   after this: a Silicon timeout there costs hours.
3. `run_tests.py --check-headers` (0 bad).
4. Mutation: `viper_mutate.py` on the closing twins (`str_call_owned_stale.c`, `str_call_owned_term_overwritten.c`,
   `str_call_array_handed_away.c`, `str_call_array_uninit.c`, `str_call_owned_handed_away.c`, `str_term_pure_arg_big.c`,
   `str_upcase_caller_vacuity.c`) and every other new must-fail test since b1, in a private `--vpr-dir`; merge with the
   b1 lane's `mut.jsonl` (`--from-results`); **NEW-N, NEW-T and NEW-P must each be killed** (invariant 2): write a twin
   for any that is not, and run it.
5. Tell the orchestrator (a line in your state file: "TEST TREE FINAL") the moment no more test file will change, so
   the final regeneration and lint can run; then finish the mutation and write your report (outcome first; every
   file's result; times over 30 s; every correction; mutation).
If your context passes about 330k tokens, write the state file and hand back.
