# edg-backend-ci2 report 1 (M4.6 session 6): fixes of the audit's B1, S1, S2, S3

**Outcome: B1, S1, S2, S3 fixed in the working tree; every check below ran and passed.** Nothing committed, no verifier run,
no check.sh whole, no run_tests.py runner. No process of mine is left (the viper_mutate / lint_viper processes `ps` shows are
other agents'). Diffs of this fix alone (against the files as edg-backend-ci left them, copied to
build/m4.6/s6/edg-backend-ci2/before/): `build/m4.6/s6/edg-backend-ci2/fix-check.diff` (check.sh) and `fix2.diff` (the rest).

## What changed [R, the diffs]
- **B1** `scripts/check.sh` `runs()`: no part -> return 0; else the helper's stdout is captured with its status
  (`answer="$(python3 scripts/check_parts.py runs "$part" "$1")" || { message; exit 1; }`), `yes` -> 0, `no` -> 1, anything
  else (another word, empty output) -> message and `exit 1`. `scripts/check_parts.py runs` now prints `yes`/`no` and exits 0;
  errors stay exit 2 (stderr), which check.sh turns into a stop. A crash, a SIGKILL, exit 1 or 2, no answer, "maybe": all stop
  the part.
- **S1** wired: `.github/workflows/ci.yml` (both `check` and `check-linux` env) `CERASTES_LONG: ${{ matrix.part == 'long' && '1' || '0' }}`
  (the PR/push entry has no `part`, so it is 0; check.sh treats 0 and unset alike; validate wants 1 for `long` and 0 or unset
  elsewhere). Off by default (`[parts] long = false`); `scripts/ci_toolchains.toml` comment now says the workflow sets it and
  that the long job's time on a hosted runner is not measured. ci.yml header comment says it too. The guard of ci.yml in
  `scripts/test_run_tests.py` (not in your list: the guard rejects any env key it does not pin, so the wiring cannot land without
  it) pins `CERASTES_LONG` (constant `CI_YML_LONG`) for both jobs plus five mutations (always 1, always 0, empty, the wrong part,
  removed).
- **S2** `scripts/check.sh` (token table, part static): `rm -rf build/vpr-regen/tests/long` after `regen_vpr.py`, so the corpus is
  the default run's (build/vpr without CERASTES_LONG has no tests/long). regen_vpr.py not touched. Note: a default run with
  CERASTES_LONG=1 has the long Viper in build/vpr, so its corpus is wider than static's; the default (unset) is what the
  nightly's static matches.
- **S3** `scripts/test_check_parts.py`: `DEFAULT_COMMANDS` pins the whole ordered list (39 commands; `{shellcheck}`, `{cases}`,
  `{base}` filled) and the default run's `commands_of` must equal it; the PR tier run is pinned too (`default_commands("origin/main")`:
  the same list minus the token table, `--pr-base=origin/main`). New tests: `test_the_stage_question_cannot_fail_open` (stub
  failure injection `SANDBOX_RUNS_FAIL=MODE:STAGE`: modes 1, 2 for every gated stage of static (6) and tests-1-of-3 (2), plus kill,
  crash, empty, garbage for `lint` and `tests`; each must exit non-zero, print no "green", name the question, and never reach
  `edg_tree.py describe`; a control run with an inert fault is green), `test_the_stage_answer_is_yes_or_no_with_status_zero`
  (check_parts.main), `test_the_token_table_of_the_part_static_reads_the_corpus_of_the_default_run` (stub regeneration writes a
  long and a normal file; the token test's corpus listing must hold only the normal one).

## Checks [R]
- `shellcheck scripts/*.sh`: no output, status 0. `bash -n scripts/*.sh`: ok. `py_compile` of the two Python files: ok.
- `python3 scripts/check_parts.py verify`: "10512 test files, 31 long: a partition for N in [1, 2, 3, 4, 5, 6, 7, 8, 9]".
- `python3 scripts/test_check_parts.py`: Ran 34 tests, OK (12 to 48 s depending on machine load).
- `python3 scripts/test_run_tests.py WiringCheckTests CiGuardTests CiProfileTests CiSelectionTests ProfileExclusionTests LongTierWiringTests`:
  Ran 92 tests, OK (16 s). `python3 scripts/test_viper_tokens.py -k check_sh_pins`: OK. `ci_profile.py check`: status 0; ci.yml
  `yaml.safe_load`: ok (actionlint not installed).
- The new tests find their faults: with the old `runs()` line put back, 24 subtests of the stage question fail (every gated stage, all
  modes); with the `rm` of tests/long removed, the corpus test fails; a default command gated on `$part` or moved fails
  `test_the_default_run_is_the_whole_check`.
- **Default unchanged**: stub sandbox, HEAD's check.sh against the new one over 9 environments (default, PR tier, CERASTES_LONG
  1/0/''/2, LONG=1 with the PR tier, PART='' alone and with the PR tier): same exit status (0,0,0,0,1,1,1,0,0), byte-identical
  stdout+stderr, same commands in order except the two added (`check_parts.py verify`, `test_check_parts.py`): ALL SAME.
- `scripts/format.sh --check` lists `src/vir/check.cpp` (another owner's file; not mine).

## For the orchestrator
- Files changed now: scripts/check.sh, scripts/check_parts.py, scripts/test_check_parts.py, scripts/ci_toolchains.toml,
  .github/workflows/ci.yml, plus scripts/test_run_tests.py (the CI guard pin, see S1). check_parts.py and test_check_parts.py are
  untracked: `git add` them in the commit (audit N7).
- Not done (audit notes): N1 (one run of regen_vpr.py `--out` scratch + the token test on the box) is still owed; nothing run here.
