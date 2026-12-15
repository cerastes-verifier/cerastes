# lint-owner-m report 2 (M4.5f3 session 4, Part M: the getter placeholder, lintcmp.py)

Outcome: DONE. (1) `__U<k>` refused like `__C<k>`/`__D<k>`; (2) `scripts/lintcmp.py` gives each lint its own `run_tests`, with a twin; the differential rerun with lintcmp itself gives the expected numbers; the proofs pass. [R] = run or read this session.

## 1. `__U<k>` [R]
- `scripts/lint_viper.py`: `UNIT_PLACEHOLDER_RE` (`(?<![\w$'.])__U[0-9]+(?![\w$'])`, beside `CELL_PLACEHOLDER_RE`); `ghost_getter_units` returns, before any other work, `(code, {}, [problems])` for a line that holds `__U<digits>` as a word ("`__U0` is the lint's own placeholder for a getter unit, no name the encoder writes"), WHETHER OR NOT the line holds a getter application. The callers (the framing row's prior, a lemma call's arguments, every ghost statement and `check`) already handle a non-None result with problems, so no caller changed. The docstring says so.
- Twin `LemmaWideningTests.test_the_lints_getter_placeholder_is_no_value_a_program_may_write` (over `ctest_nodes_count_values`): `__U0` beside the framing row's unit, `__U0` inside a unit's guard argument, `__U1` in the prior of the second framing row, `__U7` in the `check`, a lone `__U0` in a framing row's prior, and an inserted `var __U0: Int` with `assert __U0 == 0` (a line with no getter application); controls: the fixture clean, and the regex does not match `x__U0`, `v_n__U1`, `a.__U2`, `__U3x`, `__Ux`.
- Mutants (`mutate_m.py unit`): check off, returning `None` with the problems, the check only after the `pg_` test (the no-application line), the digit class: all four killed.

## 2. `scripts/lintcmp.py` [R]
- `load_lint` set aside, for the time of the load, every module of a sibling name (the lint's directory's `.py` files and packages, minus this tool's) that the process holds from ANOTHER directory; loads the lint; drops what the load imported; puts the set-aside modules back. A sibling of the lint's own directory that is already loaded stays (shared). My first version dropped every sibling name and broke `test_lint_mutate.py` (`scripts/lint_mutate.py` loads the lint through `lintcmp.load_lint`, and the drop removed `lint_mutate` itself from `sys.modules`: "Can't pickle `_init_worker`"); the final version leaves the process's own modules alone.
- Twin `test_lintcmp.py::test_two_lints_that_differ_in_their_run_tests_each_see_their_own`: two lint directories whose `run_tests.py` differ (a table `IDS`) each see their own, in both load orders; no `run_tests` is left in `sys.modules`; a foreign `run_tests` the process held is back after the load and the lint still saw its own; a same-directory already-loaded sibling stays shared; end to end through `run()` the two lints' lines differ (`new-not-in-base 5`, `gone 5`). Four mutants of `lintcmp.py` (no set-aside, no cleanup, no restore, set aside even the same-directory ones) each fail it; the first, flagged earlier (no forgetting at all), failed too.
- `test_lintcmp.py`: 13 tests OK. `test_lint_mutate.py`: 59 OK (final code; its first run in the pass, concurrent with the others, died in the forkserver on the first version of this very change, see above).

## 3. The differential with lintcmp itself [R] (`f-lintcmp.log`, `f-lintcmp2.log`, final lintcmp in the second)
`lintcmp.py --base build/m4.5f3/s4/lint-owner-m/baselint (git archive 879d6f0f) --new . --jobs 2` over `m1/vpr`: files 10541; base 786 problem lines, new 0; new-not-in-base 0; gone 786; files newly refused 0 (newly clean 540). All 786 gone lines are "unknown Viper error id `predicateinstance.no.access`" (`flc2.0.GONE`: 0 lines of any other kind). `m1/selftest`: 4441 files, base 43 lines, new 0, new-not-in-base 0. `testdata/part_m`: 6 files, base 6, new 0. (The tail of `f-lintcmp2.log` holds the TOTAL line.)

## 4. Proofs of the pass [R] (`f-*.out`)
- `lint_viper.py` over `m1/vpr`: 10541 files clean. `m1/selftest`: 4441 clean (8 batches). `testdata/{part_m,part_l,predicates}/*.vpr`: 135 clean.
- `test_lint_viper.py` full: 2272 tests OK in 678 s (2271 + the `__U` twin). `test_lintcmp.py` 13 OK. `test_lint_mutate.py` 59 OK.
- Not rerun (not in scope, no change since): `test_viper_tokens.py`.

## 5. Files
`scripts/lint_viper.py`, `scripts/test_lint_viper.py`, `scripts/lintcmp.py`, `scripts/test_lintcmp.py`. Report 1's files unchanged otherwise. No process of mine left (checked at hand-back); nothing committed.
