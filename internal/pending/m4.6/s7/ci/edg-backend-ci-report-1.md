# edg-backend-ci report 1 (M4.6 session 7): the push and pull-request jobs in parts: DESIGN, no edit made

Outcome: design done; **nothing under scripts/, .github/ or internal/ is edited; waiting for `$S/go-ci.md`.** One scratch
probe (`$S/edg-backend-ci/selection_probe.py`) already shows the central claim on the real tree (section 3). Claims are
marked [R] (read in code or output produced this session) or [I] (inferred).

## 1. What the measured jobs say (GitHub run logs, `gh api .../actions/jobs/<id>/logs`, saved in `$S/edg-backend-ci/`)

The PR tier is one job per profile, and **macOS is as close to the six hours as Linux** [R]: the six `check (macos-27)` push jobs
that ran to the end (Dec 11 to 16) took 318, 328, 329, 339, 339 and 350 min (three more failed late, at 230, 257 and 299 min);
`check (ubuntu-26.04)` push jobs 219 to 299 min, and 357 min for run 50332903393 (the 300 s timeout, failing in the tests stage). (`gh run view --json jobs`, 40 recent runs.)

Stage times, Linux, run 50396755079 (push of `6379a84b` against `cfe85aa1`, 80 files changed; the job took 281 min) [R]:
| stage | minutes |
|---|---|
| checkout 3, `ci-linux.sh` setup 3.3, discovery before the first test 2 | about 9 |
| lint 0.7, edg configuration 0.05, **harness self-test 39.7** | 40.5 (static) |
| tests (`run_tests.py --pr-base`, 18,009 outcomes) | 185 |
| viper lint 3.3; VIR self-test run 38.9 + its lint 4.4 | 46.6 |
| token table (skipped in the PR tier), walker oracle, docs | 0.3 |

Run 50332903393's Linux job (the 5 h 57 min one; 464 files changed, 1381 tests with Silicon): `Check everything` ran 16:08:54
to 21:57:31 and **stopped in the `tests` stage** (4 h 49 min: it began at 17:08:54) on the one 300 s timeout. `check.sh` is
`set -e`, so the viper lint, the VIR self-test (about 47 min) and the walker oracle and docs never ran: the job would have
needed about 6 h 45 min, i.e. it would have been cancelled at 360 min even had every test passed. [R, log lines 526 to 18888]

Stage times, macOS, run 49650195510 (243 files changed, 6,772 tests then; today 7,302) [R]: setup 8.5; lint 1; harness
self-test 45; tests 234 (16,743 outcomes); viper lint 3.5; VIR self-test 47 + lint 5.5; total 341 min.

So the unsplit PR tier is, per platform: fixed F about 9 to 13 min; static about 45 min; test-work W (tests + viper lint + VIR
share) about 232 min on Linux (4 jobs) and about 290 min x 1.08 (more tests now) = 310 min on macOS (3 jobs). W grows with the
size of the diff (50332903393: tests 289 min, i.e. W about 335 on Linux). **Nothing in the nightly's parts has run on GitHub yet**
(the first scheduled run with parts is 07:00 UTC; the last push, run 50435915072 of `506c145d`, is still in progress), so
every estimate below is from the unsplit jobs above, not from a part.

## 2. The design

### 2.1 How a push or pull-request job runs a part
A job runs `scripts/check.sh` with **both** `CERASTES_CHECK_BASE` (set exactly as now, by the pinned expression) and
`CERASTES_CHECK_PART` (`static` or `tests-K-of-N`, from the matrix entry). No new variable, **no change to the workflow's
`env:` lines, to `check.sh`'s commands, or to the CI guards that pin them**:
- `check_parts.py validate` stops refusing `CERASTES_CHECK_BASE` for `static` and `tests-K-of-N` (it still refuses it with
  `long`, and `long` still needs `CERASTES_LONG=1`, which `check.sh` refuses with the base: the PR tier never runs the long tier).
- `check_parts.py run-tests PART` and `vir PART DIR COUNT` read `CERASTES_CHECK_BASE` (the same variable `check.sh` reads
  into `pr_base`, so they cannot disagree) and pass `--pr-base=<base>` to `run_tests.py` exactly where the unsplit PR tier
  does: the part's test files, and its share of the VIR cases (with `--expect-passed`, which counts the Silicon runs the tier
  leaves out as passed, as for the whole directory). Each also calls `validate` first (defence in depth: a part never runs
  with an environment `check.sh`'s own validate would have refused).
- `check_parts.py runs PART "token table"` answers `no` when the base is set (the unsplit PR tier never runs the token
  table: its `build/vpr` is partial; the part `static` would otherwise run it, because a part has the Silicon-free
  regeneration). So the set of stages is the unsplit PR tier's, no more: `static` = the stages of the unsplit PR tier that
  need no test run; the parts = its tests, viper lint and VIR share. (Option, not taken: let `static` run the token table
  in the PR tier too; it costs the regeneration of 12,000 files in a job that already runs 45 min.)
- The Viper lint of what the part left (`lint_viper.py`, build/vpr of the part's selected Silicon tests) and the VIR share's
  lint run unchanged.

### 2.2 The selection is per test, so the parts' union is the unsplit set
`PrTier.selects(test)` (`run_tests.py:3205`) is a pure function of the test's path, its changed-ness (git diff to the merge
base + untracked files), whether a helper it includes changed, whether it is a doc example and the 1-in-8 path hash. It does
not depend on which other tests are in the invocation. Each part computes the same `git merge-base` and diff itself. A test
the push changed is in exactly one part (the hash of its path) and is run there with Silicon. [R: run_tests.py 3179 to 3225]

### 2.3 How many parts, and the job count
New fields in `[parts]` of `scripts/ci_toolchains.toml`, validated like the others (int, 1 to 64, required, no unknown
field): **`pr_macos = 4`, `pr_linux = 4`** (the nightly's `macos = 8`, `linux = 8` unchanged; `long` is never in the PR tier).
Estimated part time = F + W/N (+ worst case: a 1.45x bigger W, the 464-file push):
| N | macOS (F 13, W 310) normal / worst | Linux (F 11, W 232) normal / worst | jobs per push (2 platforms + Windows) |
|---|---|---|---|
| 2 | 168 / 245 min (**4.1 h**) | 127 / 180 | 7 |
| 3 | 116 / 168 | 88 / 124 | 9 |
| **4** | **90 / 130** | **69 / 95** | **11** |
| 5 | 75 / 107 | 57 / 77 | 13 |
`static`: about 60 min on both. **Recommendation: N = 4 on both** (the worst part about 2.2 h of 6, with room for the
runners being slower than the three I measured; N = 3 also fits, worst 2.8 h on macOS, at 9 jobs). Per push: macOS `static`
+ 4, Linux `static` + 4, Windows (unchanged, 44 min), plus the `profiles` job: 12 job entries instead of 4. Total runner time
rises about 25 percent (each part pays F). GitHub's concurrency limit on macOS runners is 5 on the free plans [I: not
checked for this organization's plan]: the 5 macOS jobs of one push fit, but a push during a nightly (9 macOS jobs per
profile, `macos-27` only at `every`) queues. Job names change for push and pull_request from `check (macos-27)` to
`check (macos-27-static)`, `check (macos-27-tests-1-of-4)` ...; **no required status check names them**: the repository's
one ruleset (`main`, id 25593856) has only `deletion` and `non_fast_forward` rules, and `main` has no branch protection
[R: `gh api repos/cerastes-verifier/cerastes/rulesets/25593856`, `.../branches/main/protection` -> 404].

### 2.4 What does not change
- Default `check.sh` (no variables): the 39 commands in order, byte-identical output: no code line of `check.sh` is touched
  (only its header comment, to say a part may now run in the PR tier). `SandboxTests` keeps pinning it.
- The nightly: `[parts] macos = 8, linux = 8, long = false` and `matrix --event schedule|workflow_dispatch` output, job for job.
- Windows: one job, unsplit (decision 0072). `ci.yml`: only comments (the `env:` lines, expressions, names, timeouts,
  actions are the same text; the guards in `scripts/test_run_tests.py` pin them and are expected to stay green: I will run
  CiGuardTests and `check_sh_problems` to confirm, and say if one of them pins something I touched).
- The docs/dev page `doc/modules/ROOT/pages/dev/testing.adoc` (its CI section describes the PR tier as one job, written in
  `b0c98f71`) will be stale: it is not in my file list; who edits it?

## 3. Proof I already have (scratch, nothing edited)
`$S/edg-backend-ci/selection_probe.py` runs the **real** `run_tests.main` with `run_one` and `prepare_native` mocked (nothing
verifies), with `--pr-base=HEAD~40` and (a) the default paths, (b) each of `tests-K-of-4`'s files (`check_parts.select_tests`),
and records, per test, whether it is run (not left unselected). Result [R: `sel-unsplit.json`, `sel-part1..4.json`]:
unsplit 10,494 tests seen, 4,893 run; the four parts 2,593 + 2,696 + 2,609 + 2,596 = 10,494 tests, no test in two parts,
**no test missing, the same run/left verdict for every one** (0 differences), 1,228 + 1,246 + 1,210 + 1,209 = 4,893. (The
28 long tests are in no part: the tier skips them, in the unsplit run too.)

## 4. The tests I will add or change (all in `scripts/test_check_parts.py`; then run the whole file and the other CI classes)
1. `EnvironmentTests`: a part beside the PR tier is valid for `static` and `tests-K-of-N`, refused for `long` (both orders of
   `CERASTES_LONG`), and `run-tests`/`vir` refuse the bad pairs themselves.
2. `StageTests`/`runs`: in the PR tier the token table answers `no` for every part; every other stage's answer is the same.
3. New `PrTierPartsTests` over the real tree with a real `run_tests.PrTier` built from synthetic changed sets (a test, a helper
   header, a doc example, nothing, and a large random set): the union of the parts' selections equals the unsplit
   selection; parts disjoint; a changed test is in exactly one part and `selects` is true there; a changed helper header
   selects the tests that include it, each in its own part; an empty change set gives only the doc examples and the
   sample. For N in (1, 2, 3, 4, 5, 8).
4. `run_tests_of` and `run_vir` with `run_tests.main` mocked: each passes `--pr-base=<base>` and exactly the part's files
   (the VIR shares with `--expect-passed` of the share size), and passes none without the base; with an empty share they
   return non-zero (a part never ends green having run nothing: it is red, the same as the nightly's, see 5); a helper
   error (`validate` raising) stops them red.
5. `SandboxTests` (check.sh in the stub sandbox): `static`, `tests-K-of-3` and every part with `CERASTES_CHECK_BASE` set run
   every command of the unsplit PR tier's list once or in every part as the nightly parts do, the token table in none, `long`
   with the base stops before anything runs; the old `("static", None, "origin/main")` case of
   `test_a_bad_part_stops_before_anything_runs` becomes `("long", "1", "origin/main")`; the stage-question fault injection
   repeated with the base set (kill, crash, empty, garbage, 1, 2) fails red.
6. `CiPartsTests`: the table with the two new fields, `matrix --event push|pull_request` entries (`part`, `label`) from
   `pr_*`, schedule/dispatch unchanged, labels unique, Windows unsplit; the parts a platform runs cover each stage once
   and every non-long test once.
7. `ci_profile.py matrix --event push|pull_request|schedule|workflow_dispatch` output before and after (saved beside this
   report); `check.sh` default stage list unchanged (the stub-sandbox comparison of session 6: old file from `git show HEAD:`
   against the new one: same commands, byte-identical stdout); `shellcheck` and `format.sh --check` if touched.

## 5. Decisions I need from the orchestrator (the defaults are what I will build)
1. **N = 4 and 4** (`pr_macos`, `pr_linux`). Alternative 3 and 3 (9 jobs a push) or 5 and 5. Default: 4 and 4.
2. The token table stays out of the PR tier's `static` (same stage set as the unsplit tier). Default: out.
3. An **empty share is red** (as in the nightly's `run-tests`, `vir`); with N at most 5 on a tree of 10,500 tests it cannot
   happen, and "green only when it owns nothing" is never reached because a part always owns at least what it hashes
   to. If you read the briefing as "green when it really owns nothing (N larger than the number of tests)", say so.
4. `doc/modules/ROOT/pages/dev/testing.adoc` and the `check.sh` header comment: I write the comment; the page is yours to assign.
5. Not done here: the 300 s timeout of `forall_not_loop_allsame_inverted.c` ("moves to the long tier only if it times out again").
