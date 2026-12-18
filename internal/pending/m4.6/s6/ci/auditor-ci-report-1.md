# Audit CI (M4.6 session 6): the nightly full check in parts — soundness-auditor report 1

W = /home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.6 (uncommitted change over HEAD 0190b331).
[R] = reproduced by me; [I] = inferred from reading, not run.

## Verdict: BLOCKING (one item, B1). Criteria (1), (3) and (4) hold; (2) holds in a fault-free run only.

## Blocking

B1. scripts/check.sh:58 — the stage question fails open.
    `runs() { [[ -z "$part" ]] || python3 scripts/check_parts.py runs "$part" "$1"; }` is used as an `if` condition, so
    every non-zero status reads as "this part does not run the stage". check_parts.py's own contract is 0 = yes,
    1 = no, 2 = error (check_parts.py:8, 287-291), and an uncaught Python exception or a killed interpreter also gives
    non-zero. [R] In a sandbox of logging stubs (my copy of the agent's, with a failure injected per command),
    `check_parts.py runs static <stage>` exiting 1 or 2 for lint / edg configuration / harness self-test / token table /
    walker oracle / docs skips that stage's commands (10, 3, 12, 2, 1, 2 commands) and the run still ends
    `check.sh: part static green (not the full check)`, exit 0. Every other command of static and of tests-1-of-3,
    failed in turn, does fail the part [R].
    Reach: I found NO fault-free path to it. Stage names are pinned (test_check_parts.py:196-230), a persistent import
    failure is caught by `validate` at check.sh:54, and the default path never asks (check.sh:58 short-circuits). It
    needs the helper itself to fail between stages (killed, transient, or a later edit that breaks the gate of the
    harness self-test, the stage that holds the guard, in the static part). I rank it blocking because it is the
    letter of criterion (2), "a part's failure not failing its job", and nobody reads a green nightly; if you read
    the criterion as fault-free behaviour only, it is the first should-fix and the verdict is PASS.
    Fix (about 6 lines + one sandbox case): keep the status, return 0 on 0, 1 on 1, and `exit 1` with a message on
    anything else; better, have `runs` print `yes`/`no` and exit 0, so that a crash (status 1) is not a "no".

## Should fix

S1. scripts/ci_toolchains.toml:173-181, .github/workflows/ci.yml:93-98,173-177 — `long = true` is offered as a switch,
    but nothing sets CERASTES_LONG=1 for the `long` job (no CERASTES_LONG in ci.yml or ci_profile.py [R grep]), and
    check_parts.py:107-108 refuses `long` without it. The job would be red at once: fail-closed, not a silent skip.
    The agent's report ("CERASTES_LONG=1 set by the part's own rule") is wrong: validate requires it, nothing sets it.
    Wire it (`CERASTES_LONG: ${{ matrix.part == 'long' && '1' || '0' }}` plus its guard) or say so in the toml.
S2. scripts/check.sh:167-170 with scripts/regen_vpr.py:54-68 — static's token-table corpus is not the default's.
    regen_vpr.py selects every verify test, tests/long included (no is_long filter) [R read]; the default full check
    (CERASTES_LONG unset) reads build/vpr without the long tier. A table entry only long-tier Viper uses passes in
    the nightly's static and fails the session's full check (and the reverse for a missing token). 31 files; small,
    but the two "full checks" disagree. Either exclude tests/long from the regeneration here or record it in 0016.
S3. scripts/test_check_parts.py:303-321 — the default run is pinned by `assertIn` of 13 commands, not by its whole
    ordered command list; the old-vs-new equality is a one-off proof (the agent's default-proof.txt, my section 1),
    not a regression test. The older static guard (test_run_tests.py:4358-4450, `^\s*` regexes) cannot see a gate:
    a later `if ...; then` around a default command passes both. Pin the full default list (39 commands) as a constant.

## Notes

N1. Not determined: the static part's token-table step has never been run (agent: "~20 min [I]"): whether
    `regen_vpr.py --out build/vpr-regen` exits 0 on the whole tree on a 3/4-core runner, its time, and the corpus test
    against it. Settle with one run of those two lines on the box (regeneration into a scratch --out). If it fails,
    static is red (fail-closed).
N2. Not determined: every duration ("each part under 4 h") is an estimate from buffered logs; the first nightly settles it.
N3. `CERASTES_CHECK_PART: ${{ matrix.part }}` is empty for a PR/push entry (no `part` key) by GitHub's expression rules
    [I, not run on GitHub; actionlint not installed]. Were it not empty, validate refuses it: a red PR, not a weak one.
N4. A slice's `run-tests` names files, so the directory-walk failures of the default test run (orphan goldens,
    unrecognized suffixes, tests hidden in skipped directories, helper headers: run_tests.py:3504-3545, 3642-3654)
    are not made there; `run_tests.py --check-headers` in static's lint stage makes all of them [R read; the sandbox
    shows static runs it]. The union holds.
N5. CERASTES_REQUIRE_E2E is not exported in a slice (check.sh:106 is inside the gate); lint_viper.py and the two
    reports run without it there [R sandbox]. Only test_*.py read it [R grep]: no effect today.
N6. scripts/test_run_tests.py:8207 — `sorted(e["profile"]...) == sorted(profiles)` became `sorted(set(...))`; a profile
    listed twice is now caught only by the label uniqueness at test_check_parts.py:445-446. The other edits of that
    file update pins and add mutations; I saw no weakened expectation.
N7. scripts/check_parts.py and scripts/test_check_parts.py are untracked: `git add` them in the commit, or the lint
    stage and the self-test list fail on a clean checkout (fail-closed).
N8. Cost, as the agent says: 54 split jobs per night, each bootstrapping and building; the Silicon cache is saved
    by one of nine. MAX_SLICES = 64 is written twice (check_parts.py:50, ci_profile.py:53).

## Checks

Criterion (1), the default unchanged — holds.
- [R] Old (HEAD) and new check.sh in the stub sandbox, 9 environments (default, PR tier, CERASTES_LONG=1/0/''/2,
  LONG=1 with the PR tier, CERASTES_CHECK_PART='' alone and with the PR tier): same exit status, byte-identical
  stdout and stderr, same commands in order except the two added (`check_parts.py verify`, `test_check_parts.py`).
- [R] Each of the 39 commands of the new default run failed in turn: the run exits non-zero, prints no green line.
- [R] `shellcheck scripts/check.sh`: clean. `bash -n`: ok. `check_sh_problems(real check.sh) == []`.
Criterion (2), the parts cover the check — holds when no helper fails (B1).
- [R] `python3 scripts/check_parts.py verify`: "10511 test files, 31 long: a partition for N in [1, ..., 9]".
- [R] `python3 scripts/test_check_parts.py`: 31 tests OK (15.7 s).
- [R read] The universe is `rt.discover(rt.default_paths())` (check_parts.py:122-133): a new directory or a new
  default path is in it by itself; slice = SHA-256 of the path, so no list to forget. A named tests/long file runs
  without `--long` (run_tests.py:3359-3361, 3558-3559), so the part `long` is not vacuous. Profile exclusions are
  per test (run_tests.py:2453-2478). An empty share fails (check_parts.py:231-233, 250-252).
- [I] VIR shares: by reading (hash of the file name, count checked against the tool's, `--expect-passed` per share).
Criterion (3), no part reads as the full check's green — holds.
- [R] static and tests-1-of-3 end "check.sh: part X green (not the full check)"; neither "all green" nor the
  long-tier line is printed. ci.yml: the step is `run: scripts/check.sh`, no continue-on-error, fail-fast false.
Criterion (4), pull requests and pushes — holds.
- [R] `ci_profile.py matrix` for pull_request and push: one macOS, one Linux, one Windows entry, no `part`; the only
  change is `label` = the profile name, so the job names `check (macos-27)`, `check (ubuntu-26.04)` are unchanged.
  schedule and workflow_dispatch: 9 macOS and 45 Linux entries (static + tests-1..8-of-8 per profile), labels unique.
- [R] `python3 scripts/ci_profile.py check`: exit 0.

## Not run
- The 92 tests of the test_run_tests.py classes the agent cites, and the whole test_run_tests.py.
- Injected failures for the part `long`, for tests-2/3-of-3, and for the stage questions of tests-1-of-3.
- regen_vpr.py, any verifier or Silicon run, check.sh whole, anything on GitHub, actionlint.
- The agent's measurement (gh run logs) and its four mutations of check.sh.

Auditor's sandbox script and its output: /tmp/claude-1000/s/148884288000/scratchpad/inject.py,
/tmp/claude-1000/s/148884288000/scratchpad/inject-out.txt. No process of mine is left; one earlier background run of
the sandbox was stopped by me (too slow) and rerun narrower. I wrote nothing in the repository beyond Python's
bytecode cache from the two commands the briefing names.
