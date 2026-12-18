# edg-backend-ci report 1 (M4.6 session 6): the nightly full check split into parts

**Outcome: built and proven locally; nothing run on GitHub.** `CERASTES_CHECK_PART` (static, tests-K-of-N, long) splits
`scripts/check.sh`; the nightly and dispatch fan out over 9 parts per macOS and Linux profile (static + tests-1..8-of-8);
the unset default is today's check (same commands, same output, plus two added check lines). The proof on GitHub is the
first nightly after the owner's push. Nothing is committed (the orchestrator commits). No verifier run, no
`scripts/check.sh` whole, no `run_tests.py` runner. No process of mine is left.

## Decisions I need (each has a default already built)
1. **The long tier is not in the nightly** (default, `[parts] long = false` in `scripts/ci_toolchains.toml`). The nightly
   never ran it (CERASTES_LONG unset, 12 SKIP lines in the logs); each long test has a limit up to 3600 s and I have no
   timing on a 4-core runner. `long = true` adds a 10th job per profile (part `long`, CERASTES_LONG=1 set by the part's
   own rule, check_parts.py validate). Say if the nightly should run it.
2. **I edited `scripts/test_run_tests.py`** (not named in my briefing; "ci_profile.py and its test" is in it, and it holds
   the guards of check.sh and ci.yml that any change to them must update). Edits (reviewable with `git diff
   scripts/test_run_tests.py`): `_YML_JOB_NAME` also allows `${{ matrix.label }}`; `_ci_yml_check_job` pins the new env
   line `CERASTES_CHECK_PART: ${{ matrix.part }}` and the artifact name `ci-${{ matrix.label }}-...`; `JOB_NAME`; the
   artifact mutations (the Windows job still names its artifact by profile, so both forms are mutated) and four new
   mutations for the part variable; the matrix expectations (a macOS/Linux entry now has `label`; a dispatch has an entry
   per part, deduplicated by profile in the existing assertions); one `.strip()` in
   `LongTierWiringTests.test_the_test_run_gets_the_flag_exactly_when_the_tier_is_on` (the default tests line is now
   indented inside an `if`). No expectation was weakened: every mutation test still applies and still finds its mutation.
   Nobody else had edited that file in the worktree (git status before my first edit showed it unmodified).
3. The nightly is now 56 jobs (5 Linux profiles x 9 + macOS x 9 + Windows 1 + profiles). On a plan with 20 concurrent
   jobs (5 macOS) it runs in waves; each job is well under the limit, the whole nightly takes longer in wall-clock. If the
   owner wants fewer jobs, lower `macos`/`linux` in `[parts]` (one number each; the partition adapts by itself).

## 1. Measurement (gh run list/view/api logs; logs in build/m4.6/s6/edg-backend-ci/*.log)
- [R] `gh run list --workflow CI --event schedule`: every nightly from 2026-12-04 to 12-17 ended at 6h01m (cancelled or
  failed at the limit) except 12-10 (43 min, red early); 12-18's run (50306918851) was still in progress at 4h06m.
- [R] Linux job 154362432453 (ubuntu-26.04, run 50069868134, 2026-12-17): job start 13:59; setup+bootstrap done 14:07:28;
  build/lint 14:08:36; edg configuration 14:08:40; harness self-test 14:08:40 to 15:01:35 (53 min: test_run_tests 1415
  tests 1212 s, test_lint_viper 2385 tests 1645 s, the others 3 min); tests stage began 15:01:35; 7,082 PASS lines
  printed by 18:32:52, then nothing till the cancel at 19:59 (stdout is block-buffered into the log and the harness prints
  in order, so printed lines are a lower bound). Linux run of 12-16 (job 153654534289): self-test 36 min (648 s, 836 s
  for the two big ones), 8,966 PASS lines by 22:19 (18:22 start): >= 2,270 outcomes per hour at CERASTES_JOBS=4.
- [R] macOS job 153654534126 (12-16): setup+bootstrap to 17:57; self-test 17:57:44 to 18:44:15 (47 min; test_run_tests
  1018 s, test_lint_viper 1466 s); tests from 18:44:15; 6,925 PASS by 22:04 (>= 2,080 per hour at 3 jobs). The macOS
  jobs of 12-17 and 12-18 failed early (lint; the zombie self-test fixed by 0190b331), so macOS has no complete stage
  timeline; [I] its speed is taken as the 12-16 lower bound.
- [R] Runners: Linux 4 jobs (`jobs = 4`), macOS 3. [R] No nightly ever finished Linux or macOS, so there are no stage
  times from a finished nightly; the box's last green full check (2 h 48 min, 24 jobs, 172 cores) lists 28,670 tests
  passed, 11,624 Viper files linted, 4,536 VIR cases, 136 goldens (internal/pending/m4.6/s5/full-check-3-green.txt).
- [I] Total work at 4 jobs: tests ~28.5k outcomes / 2,270 per hour = 12.5 h, VIR cases ~4.6k = 2 h, harness self-tests
  ~1 h, lint/regeneration/docs ~1 h: ~17 h, so at least 5 parts; 9 parts give: static ~2 h (self-test 53 min, bootstrap
  ~10 min, Viper regeneration for the token table ~20 min [I], docs, oracle), each tests-K-of-8 ~4,100 outcomes + 580 VIR
  cases ~2.3 h on Linux at the lower-bound rate, ~2.5 h on macOS, so about 1.6x margin to 4 h even if the real rate is
  1,400 per hour, and the hard limit (6 h) is 2.5x away. [I] The rates are lower bounds from buffered logs; if the first
  nightly shows a part over 4 h, raise `macos`/`linux` in `[parts]`.

## 2. Design (as built)
- `CERASTES_CHECK_PART` unset or empty: the whole check, unchanged. Set: `static`, `tests-K-of-N` (1 <= K <= N <= 64),
  or `long`. Refused (before any stage, `check_parts.py validate`) beside the PR tier (CERASTES_CHECK_BASE) and with a
  CERASTES_LONG that does not match (1 exactly for `long`, never for another part). A part ends "check.sh: part X green
  (not the full check)" and never prints "all green".
- Stages (`scripts/check_parts.py` STAGES, pinned equal to check.sh's `step` lines by test): edg tree, vlibc tree, build:
  every part (prerequisites; so are the VIR case generation, 15 s, and the two reports at the end). static: lint, edg
  configuration, harness self-test (incl. the new test_check_parts.py), walker oracle, docs, token table (against a
  Silicon-free regeneration `scripts/regen_vpr.py --out build/vpr-regen` plus the VIR cases: record 0067 item 17's own
  corpus; a part has no `build/vpr` of all tests). tests-K-of-N and long: the part's tests (`check_parts.py run-tests`),
  the Viper lint of what they leave (the same `lint_viper.py` line), and for tests-K-of-N its share of the VIR cases
  through the harness and the lint (`check_parts.py vir`).
- The rule: slice = SHA-256 of the repository-relative POSIX path (first 8 bytes) mod N, plus 1; tests under tests/long
  are in `long` only. The universe is run_tests.py's own `discover(default_paths())` (so tests/ and the doc examples, no
  drift). New file or directory: lands by itself (catch-all by construction). Slices now 1,228 to 1,361 files (N=8).
- Self-checks (a lost test fails loudly): `check_parts.py verify` runs in the lint stage of the default run and of
  static (every test in exactly one part for N = 1..9 and the counts in the toml); `run-tests` and `vir` re-verify the
  partition of the current tree before running their share; scripts/test_check_parts.py (31 tests, 22 s, in the harness
  self-test list of check.sh) pins names, slice values, the partition for N = 1..16 and 64 on synthetic trees, detection
  of a lost/doubled/moved/invented/long-in-slice test, the real tree, the environment rules, the stage table against
  check.sh, and check.sh itself run in a sandbox of logging stubs (see 3).
- ci.yml: `check` and `check-linux` take a matrix entry per part from `ci_profile.py matrix` on schedule and
  workflow_dispatch (`part` and `label` fields; the PR and push entries carry a `label` only); new env
  `CERASTES_CHECK_PART: ${{ matrix.part }}` (empty in the PR tier), job name and artifact name use `matrix.label`
  (`check (ubuntu-26.04-tests-3-of-8)`; the PR-tier jobs keep their old names `check (macos-27)`, so a required-check
  name is unchanged). Windows is not split (a slice under WSL, decision 0072, 44 min). Evidence upload per job kept;
  timeouts stay 360. Silicon cache key unchanged (shared by a profile's parts: the first night all parts miss and
  build Silicon, one save wins, the others warn).
- ci_profile.py: `[parts]` table in ci_toolchains.toml (`macos = 8`, `linux = 8`, `long = false`), validated; `parts_of`,
  `part_names`, `load_parts`, `matrices(..., parts)`, command `ci_profile.py parts PLATFORM`. ci.sh unchanged.

## 3. Proof (all local, no verifier)
- `shellcheck scripts/*.sh`: no output (ok). `bash -n scripts/*.sh`: ok. `python3 -m py_compile scripts/*.py`: ok.
- `python3 scripts/check_parts.py verify`: "10511 test files, 31 long: a partition for N in [1..9]" (5 s). Dry listing of
  each part (build/m4.6/s6/edg-backend-ci/tests-K-of-8.txt, long.txt): 1361, 1334, 1311, 1334, 1228, 1356, 1295, 1261,
  long 31; the union equals `discover`'s list, no file twice.
- **Default unchanged**: the original check.sh (saved as .../edg-backend-ci/check.sh.orig) and the new one run in the
  sandbox of test_check_parts.py (stubs log each command): the command lists are equal except two added lines
  (`python3 scripts/check_parts.py verify` in the lint stage, `python3 scripts/test_check_parts.py` in the self-test list),
  and the stdout is byte-identical (build/m4.6/s6/edg-backend-ci/default-proof.txt: "old stdout == new stdout: True").
- The same sandbox for static, tests-1/2/3-of-3 and long: every default command runs exactly once across the parts or in
  every part (the 5 prerequisite commands + VIR generation), `lint_viper.py` exactly in the slices, the replaced lines
  (tests, VIR run and lint, token table) by their part forms; I mutated check.sh four ways (tests branch emptied, oracle
  ungated, VIR share dropped, viper lint in static) and the test found each.
- `python3 scripts/test_check_parts.py`: 31 tests OK. `python3 scripts/ci_profile.py check`: ok. YAML parse of ci.yml:
  ok (**actionlint is not installed here; only `yaml.safe_load` and the repository's own ci.yml guard ran**).
- test_run_tests classes WiringCheckTests, CiGuardTests, CiProfileTests, CiSelectionTests, ProfileExclusionTests,
  LongTierWiringTests (92 tests) OK; `test_viper_tokens -k check_sh_pins` (the pin of the token-table step) OK;
  `check_sh_problems(real check.sh) == []`. I did not run the full `test_run_tests.py` (end-to-end classes need the
  front end; the session's full check runs it).
- What to look for in the first nightly after the push: the run has jobs `check (ubuntu-26.04-static)`,
  `check (ubuntu-26.04-tests-1-of-8)` ... `-8-of-8` (and the same for the 4 other Linux profiles and macos-27), each
  ending "check.sh: part ... green (not the full check)"; the longest part under 4 h (raise the counts if not); the
  static part's regeneration + token table; no job cancelled at 6 h; the 12-18 macOS failures are the zombie test already
  fixed. Sum of the `tests` summary lines "N passed" over the 8 slices should be about the box's 28,670 minus the long tier
  (and minus nothing else): that is the partition's end-to-end check.

## 4. Files changed
`scripts/check.sh`, `.github/workflows/ci.yml`, `scripts/ci_profile.py`, `scripts/ci_toolchains.toml`,
`scripts/test_run_tests.py` (guards and ci_profile tests, see decision 2); new `scripts/check_parts.py`,
`scripts/test_check_parts.py`. Not changed: ci.sh, ci-linux.sh, ci-wsl.sh. Originals saved in
build/m4.6/s6/edg-backend-ci/*.orig.
Doc pages that may want a line (not mine): doc/modules/ROOT/pages/dev/contributing.adoc (CERASTES_CHECK_PART beside the
full check), tests/README.md.

## 5. Proposal for decision 0016 (item 15), for the orchestrator to file
> 15. **The full check in parts** (owner, 2026-12-18, handoff question 1 answered (a)). Every scheduled run from
> 2026-12-04 had its macOS and Linux jobs stopped at `timeout-minutes: 360`, GitHub's limit for a hosted runner's job: on
> 3- and 4-core runners the full check needs about 17 hours of work (the tests alone at roughly 2,000 to 2,300 outcomes per
> hour, 28,000 outcomes), so item 9's single job no longer fits. `scripts/check.sh` takes `CERASTES_CHECK_PART`
> (unset: the whole check as before): `static` (the stages that need no test run, the token table against a Silicon-free
> regeneration), `tests-K-of-N` (the tests whose path hashes to slice K, the Viper lint of what they leave, and slice K of
> the VIR self-test's cases) and `long` (tests/long, CERASTES_LONG=1; the nightly does not run it, as before). The first
> three stages, the generation of the VIR cases and the two reports run in every part. The slice of a path is a hash, so a
> new test lands in a part by itself; `scripts/check_parts.py verify` (in the lint stage) and the part runs check that every
> test file is in exactly one part, and `scripts/test_check_parts.py` runs check.sh in a sandbox to pin that the parts
> run every command once. The `[parts]` table of `ci_toolchains.toml` sets N per platform (8 and 8, 9 jobs per profile);
> `schedule` and `workflow_dispatch` run every part of every macOS and Linux profile, pull requests and pushes keep the one
> PR-tier job per reference profile, Windows is one job. A part never prints "all green". Amends item 9 (the timeout stays
> 360 minutes per job; each part is expected under 3 hours) and item 14 (the full check is the union of the parts).
> Consequence to watch: a nightly is about 56 jobs.
