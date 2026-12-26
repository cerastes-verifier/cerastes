harness-f: done. [R] SystemFixtureTests' pinned list is the directory's 21 headers (matches `ls`); not committed.
[R] `test_run_tests.py SystemFixtureTests` (CERASTES_TIME_SCALE unset, under memrun): Ran 5 tests, OK, exit 0.
[R] `run_tests.py --check-headers`: "14083 of 14083 headers ok, 0 orphan golden files, 1 skipped", exit 0.
Changed [R]: scripts/test_run_tests.py, class docstring L20029-20033, pinned list L20060-20065, comment and area rule L20067-20070; tests/README.md old L431-432 -> new L431-433 (end of the system_fixture bullet). Full path prefix: /home/matt/Documents/cerastes/cerastes/.claude/worktrees/ci/

## Follow-up (five more fixture headers), not committed
[R] Pinned list is now the directory's 26 headers (matches `ls`); `sysfix_raw_` joins the scalar prefixes.
[R] New test SourceBytesOfTestFilesTests.test_the_null_characters_of_the_fixture_headers_are_there: each of the two headers holds exactly one NUL,
    pinned as b"\n\x00#if -1 < 9223372036854775808\n" (sysfix_raw_null_condition.h) and b"\n\x00#define SYSFIX_RAW_\xc3\xa9(v) v ## 8\n" (sysfix_raw_null_define.h).
[R] Twin (harness-f/twin.py, on a scratch copy with the NULs removed): the new test fails, 2 subtest failures.
[R] test_run_tests.py SystemFixtureTests SourceBytesOfTestFilesTests (CERASTES_TIME_SCALE unset, memrun): Ran 10 tests (5 + 5), OK.
[R] run_tests.py --check-headers: "14088 of 14088 headers ok, 0 orphan golden files, 1 skipped".
[R] check_paths.py: exit 0 (151578 paths checked). check-attr text on both headers: "text: unset".
Lines changed: scripts/test_run_tests.py L20031-20032 (docstring), L20064-20066 (list), L20070 (prefixes), L21634 (docstring), L21659-21667 (new test);
.gitattributes L16-18; tests/README.md L431-433.

## Second follow-up (three more fixture headers), not committed
[R] 29 headers and pp_system_raw_hidden_define.c were already there (no wait). Pinned list is the directory's 29, sorted (matches `ls`).
[R] The area check reads *.c and *.cpp in every area (sysfix_raw_raw_string.h is used only by pp_system_raw_raw_string.cpp).
[R] test_run_tests.py SystemFixtureTests SourceBytesOfTestFilesTests (CERASTES_TIME_SCALE unset, memrun): Ran 10 tests, OK.
[R] run_tests.py --check-headers: "14091 of 14091 headers ok, 0 orphan golden files, 1 skipped". check_paths.py: exit 0 (151584 paths).
[R] The three new headers hold no NUL, CR or other control byte, so no byte pin was added.
Lines changed: scripts/test_run_tests.py L20064-20068 (list), L20074 (*.c and *.cpp). tests/README.md unchanged (`sysfix_raw_*.h` covers them).
