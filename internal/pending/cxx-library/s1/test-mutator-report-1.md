# test-mutator, report 1: part T in the harness. DONE, uncommitted. One self-test is RED from another agent's change (first item below).

## For the orchestrator first
1. RED: `RealTagCoverageTests`: the back-end diagnostic `user_header_passed_by` (diagnostics.def 168, system_read.cpp; not mine) has no
   `rejected`/`frontend-error` test and no `UNTESTED_BY_FRONTEND_ERROR` entry. check.sh would stop there. Owner of that rule, or me on your word.
2. Session 2 needs (files not mine): walker_oracle.py and check_doc_examples.py read only `<test>[.<mode>].golden`: the oracle fails on the
   ten renamed goldens. regen_vpr.py, rejections.py, mutate.py do not skip a tie whose library is not installed (driver exit 2 there):
   call `run_tests.unavailable_library(exp, env)`. CI's part list (ci_profile.part_names) does not name `libcxx`: left out, Linux CI loses
   libc++ at the switch and nothing turns red. The pass without `--long` leaves out tests/long/vlibc/string_cxx_strcmp.cpp and its twin.
3. A regeneration against the base shows the 2 new tests as differences by design (the base driver refuses `--stdlib=`).

## Built
- run_tests.py: `--stdlib=` pattern in verify-options (libc++, libstdc++, libstdc++-N; one library; c++20-only test); tied test skipped by
  name where env.sh has no row (no table: exit 2); native-ok of a tie (clang `-stdlib=`/`--gcc-install-dir=`, GCC only at the row's major;
  a canary per library that fails on any other library); `--stdlib=libc++` second pass; goldens per library (read, orphan, update).
- run_contracts.py leaves out libc++ ties and `libstdc++-N` ties unless GCC N. check_parts.py: part `libcxx`, check.sh not changed.
- test_run_tests.py: new classes Stdlib{Header,Selection,Run,FrontEnd,Native}Tests, LibraryGoldenTests, ContractsTieTests,
  RealLibraryCanaryTests; ci-linux pins and 7 mutation rows. Fake compiler answers `-dumpversion`. test_check_parts.py: SecondPassPartTests.
- tests/scalar/stdlib_libstdcxx_off_type.cpp + negative/..._wrong.cpp: `char_traits<char>::off_type` is `long` under libstdc++, so
  `kind_of(long)` is chosen (verified 1; under libc++ the same program fails its postcondition: tried both).
- Uses env.sh `CERASTES_CXX_LIBRARY_<ID>_MAJOR` and `_GCC_INSTALL_DIR` (edg-backend-A's additions).

## Choices beyond the briefing (please accept or overrule)
- A tie on ANY test with a C run is a header error (not only C-only): mutate/regen/rejections forward the option to every mode.
- In the pass: C runs dropped; native-ok with clang and libc++ only; NO CI profile exclusion applied (it would turn any failure into a pass);
  run names `<test> [c++20, libc++]`; `--stdlib` of the harness takes `libc++` only. Part `libcxx` refuses `--time-limit-report=`
  (check.sh reruns lost tests without `--stdlib=`).

## Run
- New pair, prover: 8 passed, 0 failed (memrun run_tests.py -j 2).
- Second pass over the whole default selection, frozen t1 driver, -j 4: 187 tests, 220 passed, 0 failed, 15 skipped, 48 long skipped,
  clang native 31 (test-mutator/pass.log).
- Default run, no tools (every command and outcome recorded), base harness vs changed: no base command or outcome of an existing test
  changed; only the 2 new tests add (44406 to 44413 commands) (test-mutator/same_commands.{py,log}). NOT run: tests/scalar with the prover.
- Harness mutants: 39 of 39 killed (40th equivalent, the code simplified), 11 of 11 in check_parts/run_contracts (test-mutator/mutants*.py).
- test_run_tests.py: 178 classes, red only RealTagCoverageTests (item 1) and TimeScaleRunTests, fixed in run_tests.py and rerun OK.
  test_check_parts 75 OK, test_run_contracts 71 OK, test_mutate 392 OK, test_viper_mutate 129 OK.
- --check-headers 15564/15564, 0 orphans; check_doc_examples OK; check_parts.py verify OK.
- NOT run: BootstrapGitEnvironment/Hermetic/TreeScriptTwin classes (they rewrite build/); test_lint_*, walker_oracle, viper_tokens,
  lintcmp, vlibc_contracts, object_identity, check_paths suites; check.sh; mutate.py on the new pair; macOS.
- tests/README.md is not updated (the plan gives it to session 2).

## Counsel: 1 of 2 (counsel-test-mutator-1.md), followed
Dual-mode tie: header error. Native in the pass: clang + libc++. Exclusions in the pass: none (I had proposed otherwise). check_parts: a part
`libcxx` with the conditions above. It says one of its own read-only commands had a `cd /`; nothing changed.

No process of mine runs. State for part P: test-mutator-state.md.
