# edg-backend-ci report 2 (M4.6 session 7): the push and pull-request jobs in parts: BUILT

Outcome: built as designed and approved (go-ci.md: N = 4 and 4, token table out of the PR tier's `static`, empty share red).
**One guard of `scripts/test_run_tests.py` (the test-mutator's file) pins the old push matrix and fails until a 2-line patch is
applied: `CiSelectionTests.test_the_matrix_command_prints_three_json_lines`** (details in section 3; the patch is ready and was
run). Everything else green. Nothing committed. Claims: [R] = output produced this session.

## 1. Files changed (all mine; none under third_party, tests or src)
- `scripts/ci_toolchains.toml`: `[parts]` gets `pr_macos = 4`, `pr_linux = 4` (comment with the measured basis).
- `scripts/ci_profile.py`: `PARTS_FIELDS` + the two fields (validated as the others: required int 1 to 64, no unknown field);
  `parts_of(table, tier="full"|"pr")` (the PR tier uses `pr_*` and never has `long`); `load_parts(path, tier)`; `full_check`
  replaced by `tier_of(event)` (`pr` for push and pull_request, else `full`); `matrix` uses it; command
  `parts PLATFORM [--event E]`; `matrices(profiles, names, parts=None)` unchanged (so the existing callers still work).
- `scripts/check_parts.py`: `pr_base()` (the one reader of `CERASTES_CHECK_BASE`, as check.sh's `${...:-}`), `pr_args()`;
  `validate` accepts the base with `static` and `tests-K-of-N` and refuses it with `long` (message names decision 0057);
  `runs(part, stage, environ=None)` answers `no` for `token table` when the base is set; `run_tests_of` and `run_vir` call
  `validate` first and hand `run_tests.main` `--pr-base=<base>` before the part's files (and before `--expect-passed` for
  the VIR share); docstring.
- `scripts/check.sh`: **comment only** (4 lines in the header: a part may run in the PR tier). No code line.
- `.github/workflows/ci.yml`: **comments only** (3 lines). The `env:` lines, expressions, names, timeouts, actions are the same text.
- `scripts/test_check_parts.py`: 50 tests (35 before): section 2.
- `internal/decisions/0016-ci.md`: the amendment at the end of item 15 (the numbers, the mechanism, what is unchanged).
Not changed: `check.sh`'s commands, `test_run_tests.py` (see 3), `doc/` (the dev page: section 5).

## 2. Proofs
- `python3 scripts/test_check_parts.py`: **50 tests OK** (77 s) [R]; also OK with `CERASTES_CHECK_BASE=origin/main
  CERASTES_CHECK_PART=static CERASTES_LONG=0` in the environment (the quick classes; the module clears the three variables
  in `setUpModule`, because the PR-tier static job now has them set when it runs this file).
  New or changed: `EnvironmentTests` (the base valid with static and tests-K-of-N, refused with long in every
  `CERASTES_LONG` setting; the base read as check.sh reads it); `StageTests` (in the PR tier the token table is `no` in every
  part and every other stage's answer is unchanged); `SandboxTests` (check.sh in the stub sandbox: every PR-tier part ends
  `part ... green (not the full check)` and never `all green` nor the unsplit tier's `green in the PR tier`; the parts
  together run every command of the unsplit PR tier's list once or in every part, with the token table in none, and equal
  the nightly parts' lists minus the regeneration and corpus lines; the stage question's faults (exit 1, 2, killed, crash,
  no answer, garbage) fail every gated stage red with the base set; `long` with the base stops before anything runs);
  `CiPartsTests` (the table; `tier_of`; push and pull_request: 5 entries per platform, `static` + `tests-1..4-of-4`, labels
  unique, never `long`, Windows one unsplit job, 11 jobs; the `matrix` and `parts` commands per event; every stage and every
  test covered in both tiers; `long = true` adds `long` to the full check only);
  new `PrTierPartsTests` (the real tree, 10,575 test files, real `run_tests.PrTier` over five change sets: nothing, one
  test, a helper header, 97 spread tests, a long test): the union of the parts' selections is the unsplit selection for
  N = 1, 2, 3, 4, 5, 8 (N = 4 computed from each part's own files), no test in two parts, no long test ever; a changed test
  is in exactly one part and selected there; a changed helper header selects each test that includes it, in that test's part;
  `run_tests_of` and `run_vir` hand `run_tests.main` exactly `--pr-base=<base>` + the part's files (and the VIR share with
  `--expect-passed` of its size, four shares of 103 cases partition them), and no `--pr-base` without a base; an empty share
  returns 1 and never runs; a refused environment stops them (`PartError`, exit 2).
- The real `run_tests.main` with `run_one` mocked (nothing verified; scratch `$S/edg-backend-ci/selection_probe2.py`),
  `--pr-base=HEAD~40` [R]: the unsplit run and `cp.run_tests_of("tests-K-of-4")` for K = 1..4 with `CERASTES_CHECK_BASE` in the
  environment: 10,530 tests seen each way, 4,929 run (the rest left to the full check), union == unsplit, none twice; the parts
  1,850 + 1,978 + 1,865 + 1,878 tests, Silicon for 485 + 528 + 466 + 491 (= 1,970 of 7,571 reaching Silicon).
  (Earlier on the first tree with the design probe: 10,494 / 4,893, same result.)
- `ci_profile.py matrix --event ...` before and after (`$S/edg-backend-ci/matrix-{before,after}-*.txt`) [R]: **schedule,
  workflow_dispatch and dispatch `--select all`: byte-identical**; push and pull_request differ, and only in the macOS and
  Linux lists: 5 entries each (`static`, `tests-1-of-4` .. `tests-4-of-4`, `label` = profile + part), Windows the same one
  entry; 11 jobs. `ci_profile.py check` ok; `check_parts.py verify`: 10,575 test files, 34 long, a partition for N = 1..9 (4 included).
- `check.sh`: the old file (`check.sh.orig`, HEAD's) against the new one in the stub sandbox over 12 environments (default,
  PR tier, `CERASTES_LONG=1`, static / tests-K-of-3 each with and without the base, long): same exit, same stdout, same
  commands in all 12 [R]; `test_the_default_run_is_the_whole_check` pins the default list (39 commands) and passes.
  `shellcheck scripts/check.sh` and `bash -n`: ok; `py_compile` of the three scripts: ok; `ci.yml` parses (`yaml.safe_load`;
  actionlint not installed, not run).
- `scripts/test_run_tests.py` classes WiringCheckTests, CiGuardTests, CiProfileTests, CiSelectionTests, ProfileExclusionTests,
  LongTierWiringTests: 92 tests, **1 failure** (section 3), the rest OK; `test_viper_tokens.py -k check_sh` OK. The whole
  `test_run_tests.py` was not run (end-to-end classes need the front end).

## 3. The pin in `scripts/test_run_tests.py` (the test-mutator's file; the orchestrator arranges the edit)
`CiSelectionTests.test_the_matrix_command_prints_three_json_lines` (line 8189) compares `matrix --event push` byte for byte with
the old one-entry-per-profile output and then asserts each entry's keys are `["jobs","label","profile","runner"]`. Both are the
behaviour this work changes. The replacement is in `$S/edg-backend-ci/test_run_tests.patch` (`diff -u`, 25 lines: the expected
output is the five entries per platform, and the keys gain `"part"`); with it applied (on a copy) CiSelectionTests, CiGuardTests
and CiProfileTests are 63 tests OK [R]. No other guard pins a line I changed (the workflow's guards pin text I did not touch).

## 4. What a reader should know / not measured
- Part times are estimates from the unsplit jobs (F + W / N), 70 to 95 minutes Linux and 90 to 130 macOS; **nothing ran on
  GitHub yet.** First push after the commit: read the longest part (macOS `tests-K-of-4`), and that `static` is about an hour.
  If one is over 4 hours, raise `pr_macos` or `pr_linux` in `scripts/ci_toolchains.toml` (no other change).
- The static job's `lint` stage runs `check_parts.py verify` and `test_check_parts.py` (50 tests, 77 s) in the harness self-test
  list: the PR-tier static job is about a minute longer than the unsplit tier's static stages.
- Job names change for pushes and pull requests: `check (macos-27-static)`, `check (macos-27-tests-1-of-4)`, ...; no required status
  check names them (`gh api repos/cerastes-verifier/cerastes/rulesets/25593856`: `deletion`, `non_fast_forward`; main has no
  branch protection) [R]. macOS jobs of one push: 5; GitHub's concurrency cap for macOS [I: 5 on the free plans; not checked
  for this organization] is not exceeded by one push, but a push during a nightly queues.
- An empty share is red (as decided); with N = 4 on 10,575 tests it cannot happen.
- The quirk of the unsplit tier that carries over: a test counted "left to the full check" in a part is counted by that part's
  summary line (`N Silicon runs left to the full check (PR tier)`): the parts' sums equal the unsplit number.

## 5. For the dev page (`doc/modules/ROOT/pages/dev/testing.adoc`, the CI section), said exactly
Before (session 6): "pull requests and pushes run the PR tier as one job per reference profile; the schedule and a dispatch run
the full check in parts". Now: **pull requests and pushes also run in parts**: the PR tier of each reference profile (macos-27,
ubuntu-26.04) is five jobs, `static` (every stage that needs no test run: lint, EDG configuration, harness self-tests, walker
oracle, docs) and `tests-K-of-4` for K = 1 to 4 (a fourth of the tests, of the VIR self-test's cases and the Viper lint of
what they leave), each with `CERASTES_CHECK_BASE` set, so the Silicon runs are those of the unsplit PR tier (changed tests, doc
examples, the 1-in-8 sample, a changed helper's includers), each test in one part; Windows stays one job (11 check jobs a
push). The PR tier does not run the token table or `long`. The counts are `pr_macos` and `pr_linux` in `[parts]` of
`scripts/ci_toolchains.toml` (the nightly's are `macos` and `linux`). `check.sh` with both variables ends `check.sh: part <part>
green (not the full check)`. Job names carry the part.

State: `$S/edg-backend-ci-state.md` (done). Processes: none running. Scratch only under `$S/edg-backend-ci/`.
