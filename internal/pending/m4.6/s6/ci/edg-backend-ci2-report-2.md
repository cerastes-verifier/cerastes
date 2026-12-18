# edg-backend-ci2 report 2 (M4.6 session 6): F1 and S3r of the re-read

**Outcome: both done, checks pass.** Nothing committed; no verifier, no check.sh whole, no test_run_tests.py whole.

## F1 (fail closed): the head of check.sh under a job's environment [R]
`scripts/test_run_tests.py` `LongTierWiringTests.run_head` (about line 16481) now also drops `CERASTES_CHECK_PART` from the
environment it passes to the real head of check.sh (diff of this change alone):
```
-        clean = {k: v for k, v in os.environ.items() if k not in ("CERASTES_LONG", "CERASTES_CHECK_BASE")}
+        # the job's own environment (ci.yml sets the part, the tier and the base at job level) must not reach the head under test
+        clean = {k: v for k, v in os.environ.items() if k not in ("CERASTES_LONG", "CERASTES_CHECK_BASE", "CERASTES_CHECK_PART")}
```
Other places that run check.sh or read the job's variables, searched (grep of CERASTES_LONG / CERASTES_CHECK* / check.sh / os.environ
in every test_*.py and the tools they run): none. The other uses of the real check.sh in test_run_tests.py only read its text
(lines 4787, 8501, 16400, 16475, 16523, 16536; `run_head` is the one that runs it); test_check_parts.py's sandbox builds its
environment from scratch; the other self-tests of the stage (test_viper_tokens, test_lint_*, ...) read the text or no such variable.
Swept: the six CI classes (WiringCheckTests, CiGuardTests, CiProfileTests, CiSelectionTests, ProfileExclusionTests,
LongTierWiringTests, 92 tests) OK under each of `CERASTES_CHECK_PART=static CERASTES_LONG=0`, `CERASTES_CHECK_PART=tests-1-of-8`,
`CERASTES_CHECK_PART=long CERASTES_LONG=1`, `CERASTES_CHECK_BASE=origin/main`, and no variable.

## S3r: the environment of each stub command [R]
`scripts/test_check_parts.py` (diff: build/m4.6/s6/edg-backend-ci2/fix3-test_check_parts.diff):
- every stub (python, the shell scripts, the VIR self-test) appends ` [E2E=<value>]` to its log line when
  `CERASTES_REQUIRE_E2E` is set in its environment;
- `DEFAULT_COMMANDS` marks ` [E2E=1]` on every command from `test_run_tests.py` to the end (and none before), with a comment saying
  what it means; the pinned default list and the PR-tier list compare with the marks (`commands_of(run, environment=True)`); the
  cross-part comparisons strip them (`commands_of(run)`), since the slices do not run the stage that exports it (audit N5);
- new `test_the_part_static_runs_the_self_tests_with_the_front_end_required`: in `static` the twelve self-tests carry the mark,
  nothing before them does, and a slice runs no self-test.
Mutations of check.sh, each found: the export gated on `-n "$part"`, dropped, or moved to the lint stage (default pin and PR pin
fail, 2 each); the export gated on `-z "$part"` (the default has it, `static` loses it): the new static test fails.

## Checks [R]
- `CERASTES_CHECK_PART=static python3 scripts/test_run_tests.py LongTierWiringTests WiringCheckTests CiGuardTests`: Ran 44 tests, OK.
- the same with the variable unset: Ran 44 tests, OK.
- `python3 scripts/test_check_parts.py`: Ran 35 tests, OK (37 s); also OK with `CERASTES_CHECK_PART=static CERASTES_LONG=0` set (34 tests before the new one).
- `python3 -m py_compile` of both files: ok. No process of mine is left.
