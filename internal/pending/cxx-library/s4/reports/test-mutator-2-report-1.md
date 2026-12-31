# test-mutator-2, report 1: tests of the build's check (Part B)
**Outcome: written and run on S/frozen/b1. All green except the Audit B rows, which are red there as they must be; they wait for the next frozen build. No program that should be refused was found accepted, beyond Audit B's.**
## Round 2 (the orchestrator's answer: the skipped-group rule stands)
other_condition now includes headers/build_check_other_platform.h in `#else` (verified on b1). New: negative/both_lines_in_file (refused at the
libc++ line, green on b1); in_header.cpp with headers/build_check_{guarded,once}.h (verified on b1); negative/header_under_cerastes (refused at
headers/build_check_guarded.h:L3; RED on b1, as expected). Now 5 positives, 32 negatives, 5 headers: the next build's command 1 runs them by the
same globs. Red on b1: header_under_cerastes, under_cerastes x3, undef x3. check-headers 16689 OK.

## Files of Commit B (mine)
tests/annotations/build_check_{libstdcxx,libstdcxx15,libcxx,other_condition}.cpp; headers/build_check_{line,twice}.h; negative/build_check_*.cpp (30);
scripts/test_build_check.py (new); scripts/run_selftests.py (one SUITES line); scripts/test_run_tests.py (MACROS +6 as new kind `cxx`;
`test_the_program_uses_every_macro` leaves `cxx` out, since its program is C too; two new tests run the C++ check through the comparison).
tests/README.md, test_run_contracts.py: unchanged (no rule change; no list there needs the names). Driver self-test checks added: none.
## Mutants (one build, chosen by environment variable; S/test-mutator-2/{mutants,judge,hdr}.py, mutants.out, hdr.out)
Killed: check_macro, written, span_start, span_end, place hook, record hook, written pass, any_line, bom, bytes, column, close_paren, low_digit,
spaces, splice, both comment forms, trailing, character column, message, paste-excused (`written`), place by line only, parent+spanning together.
Header: each listed line removed, both major assertions, `::` dropped, `name()` to `name`, value line emptied: each red.
Survive, with the reason:
- parent / spanning, singly: each covers the other. An argument-expanded record HAS a parent (ID(CHECK): parent=ID), so the code comment
  "an argument that is expanded before it is substituted has no parent" does not match what was measured; a third layer: a record is exempt
  only when the candidate is its own root.
- program_macro: a program macro expanded from <cerastes.h> is already program_macro_in_system_file.
- undef, predefined, cmdline, any_path, any_name: a program cannot define or undefine these names (annotation_macro_changed, -D refused);
  no other macro of the header reads configuration from one number.
- name: places and records need the check's own name at the place. directive: a directive that expands the check is a front-end error.
- open_paren: a function-like invocation has `(`. not_a_number, high_digit: the digit and trailing tests refuse the same words.
- verified_file: a system file's reads are not reported. start_zero, before_line_start: unreachable from a program's text.
- measured pass: no listed name is refused by the measured groups alone; live when the list gets one (the positives then cover it).
- Audit B's new conditions: NOT mutated (not built when the mutants ran).
## Ran
- 46 test runs on b1 (prover): 39 pass, 7 red = the Audit B rows (other_condition, under_cerastes x3, undef x3). read_twice passes on b1.
- test_build_check: 16 tests, 4 s; on b1 with the header of that moment all green but `2^2` (3 failures); rerun with W's header (parentheses added meanwhile): 16 OK, 1 skip (_LIBCPP_ABI_VERSION).
- TwoReadings{Header,Driver,TokenBoundary}Tests, LemmaAnchorTests: 22+ OK on b1; check-headers, check_paths, test_run_selftests OK; lint_viper 10 files clean;
  run_contracts --sweep --level 1: 2 same; test_check_parts 83 OK (480 s).
## Not run
Anything on the next frozen build; all of test_run_tests; run_selftests; check.sh; mutate.py; macOS; libc++ under a second pass (tied tests never).
## Remaining, on the next frozen build <F> = S/frozen/<name>/cerastes (from W)
1. `MEM_ONE=12G flock -n build/cxx-library/s4/runner.lock build/cxx-library/s4/tools/memrun python3 build/cxx-library/s4/tools/frozenrun.py <F> -j 2 tests/annotations/build_check*.cpp tests/annotations/negative/build_check*.cpp`
2. `python3 build/cxx-library/s4/test-mutator-2/suite.py <F>`
3. `python3 build/cxx-library/s4/tools/frozenclass.py <F> TwoReadingsHeaderTests LemmaAnchorTests TwoReadingsDriverTests TwoReadingsTokenBoundaryTests`
The expected tag of the new refusals is `cerastes-config_macro_read` at the check's line (my assumption; instance 2's to meet or to report).
`#pragma push_macro("_GLIBCXX_DEBUG")` before the line is accepted by b1; instance 2's briefing covers it, I added no test.
## Left
S/test-mutator-2/wt (a registered worktree, holds the mutant patches) and S/frozen/test-mutator-2: mine, remove with the session's cleanup. No counsel call.
