# Audit CI, M4.6 session 7 (question 656: the push and pull-request jobs in parts): report 1

Auditor: soundness-auditor, read-only. Start 03:53:16 UTC, report written 04:04 UTC (inside the 20-minute box).
Audited: `git diff 506c145d refs/tmp/m4.6-s7-ci` (snapshot f5d8258a), the nine CI files only, in the audit worktree
`/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.6/build/m4.6/s7/audit-ci-wt` (W below).
The diff of the two revisions also holds six `.claude/agents/*.md` files (commits 0c337839, 021d01d2): not CI, not audited.

## Verdict: PASS. Blocking items: none.

Three should-fix items (evidence labelling, test strength, one silent default) and five notes. None lets a part end
green having skipped a stage or a test it owns.

## Answers to the four questions

### 1. Can a push or pull-request part end green having skipped a stage or a test it owns? No path found.
- `scripts/check.sh` and `.github/workflows/ci.yml` differ from 506c145d in comment lines only (reproduced: `diff` of
  both files with `^\s*#` lines removed is empty). So `runs()` of check.sh (session 6's blocking item) is the reviewed text.
- The stage question with the base set: only one answer changed. Enumerated old (506c145d) against new `runs` over
  4 parts x 12 stages x 3 environments: the single difference is `static` / `token table` / base set: yes -> no
  (`scripts/check_parts.py:134-141`). `parse` and the unknown-stage refusal come before the new test, so a bad part or
  stage is still exit 2 and check.sh stops.
- A helper fault with the base set: `SandboxTests.test_the_stage_question_cannot_fail_open_in_the_pr_tier`
  (`scripts/test_check_parts.py:461`) runs 8 gated stages x 6 faults (exit 1, 2, killed, crash, no answer, garbage) with
  a control; read and run (50 tests OK, 82 s).
- An empty or unreadable selection: `run_tests_of` and `run_vir` return 1 on an empty share
  (`check_parts.py:260-262`, `:280-282`); a `UsageError` from discovery is exit 2; both under `set -e`.
- A wrong `CERASTES_CHECK_BASE`: `rt.pr_tier` raises `UsageError` (run_tests.main returns 2, before build/vpr is
  touched) for `0000000000000000000000000000000000000000`, `no-such-ref` and `" "` (reproduced in-process). Every
  `tests-K-of-N` part is then red. `static` does not read the base as a commit (note N1).
- A part name that validates but selects nothing: `tests-5-of-4`, `tests-0-of-4`, `tests` are refused through check.sh
  with the base set (status 2, 0 stage commands, no green line; reproduced in the stub sandbox). Any accepted
  `tests-K-of-N` with no file is red by the empty-share rule.
- The base reaches the harness: with `CERASTES_CHECK_BASE=abc`, `cp.run_tests_of("tests-K-of-4")` (rt.main mocked) hands
  `--pr-base=abc` as argv[0], no other option, then its files; with the base empty or unset, no `--pr-base`
  (reproduced). check.sh reads the variable from its environment and never changes it, so the helper reads the same value.

### 2. Is the union of the four parts exactly the unsplit PR tier's selection, and `static` its static stages? Yes.
- Selection, reproduced on the real tree of W (10,539 test files, 34 long) with real `rt.pr_tier` change sets:

  | base | files changed | unsplit selected | union of parts (N = 4, 8, 1) | equal | in two parts |
  |---|---|---|---|---|---|
  | none | 0 | 1,748 | 1,748 | yes | 0 |
  | 506c145d | 18 | 1,748 | 1,748 | yes | 0 |
  | HEAD~40 | 1,910 | 2,754 | 2,754 | yes | 0 |
  | HEAD~200 | 6,245 | 4,779 | 4,779 | yes | 0 |

  Each part's selection was taken over that part's own `select_tests` share. No long test is ever selected.
  `PrTier.selects` (`scripts/run_tests.py:3206-3212`) reads only the test's own path, the change set and the test's
  includes; `in_pr_sample` hashes the path relative to the root (`:3194-3198`), so naming files instead of
  directories changes nothing. `rt.discover` over each of the four explicit shares returns exactly the files named.
- The four argv lists together are every non-long test, none twice (10,505 files; reproduced with rt.main mocked).
- Stages, reproduced in the stub sandbox with N = 4 and my own comparison: every command of the unsplit PR tier is run
  by `static` alone, by the four slices (`lint_viper.py`), or by all five (the two tree checks, the build, the VIR
  generation, the two reports), except the three the parts replace (`run_tests.py --pr-base=B`, the VIR run, the VIR
  lint) by `check_parts.py run-tests PART` and `check_parts.py vir PART build/vir-selftest 4200`. No part runs a
  command the unsplit PR tier lacks apart from those. The token table is in no part, as in the unsplit PR tier
  (`check.sh:186-189`). No stage of the unsplit PR tier is run by no job.
- The matrix: `ci_profile.py matrix --event push` and `--event pull_request` give `static` and `tests-1..4-of-4` for
  `macos-27` and `ubuntu-26.04` and one unsplit Windows entry: 11 jobs (reproduced).

### 3. Are the default `check.sh`, the nightly's parts and Windows unchanged? Yes.
- Default run, the unsplit PR tier and `CERASTES_LONG=1`: old check.sh text against new in the stub sandbox: same
  status, same output, same 39 commands (reproduced).
- Nightly parts: `validate` over 225 combinations (15 names x 3 bases x 5 `CERASTES_LONG` values) differs from
  506c145d in 16, all with the base set; `runs` differs only with the base set; `run_tests_of("tests-3-of-8")` with no
  base hands rt.main the same argv old and new (1,316 files). The nightly sets no base.
- Matrices for `schedule`, `workflow_dispatch`, `workflow_dispatch --select all` and
  `--select "ubuntu-24.04, macos-27"`: byte-identical old and new (55, 55, 73, 18 jobs; compared in-process, because
  the old script cannot run outside the repository). The profiles of the toolchains file are identical; `[parts]` gains
  `pr_macos = 4`, `pr_linux = 4`.
- Windows: the same single entry on every event, `ci.yml` unchanged in code, `scripts/ci-wsl.sh` not in the diff.

### 4. Does `validate` still refuse what it refused and is not now allowed? Yes.
- The 16 changed combinations are exactly: base set, part `static` or `tests-K-of-N`, `CERASTES_LONG` not 1 (old
  REFUSED, new ok). Nothing else changed: `long` with a base is refused in all five `CERASTES_LONG` settings,
  `CERASTES_LONG=1` outside `long` is refused, `long` without it is refused, bad names are refused.
- Through check.sh (sandbox): `long` + base: status 2; `long` + base + `CERASTES_LONG=1`, `static` + base +
  `CERASTES_LONG=1`: status 1; `tests-1-of-4` + `CERASTES_LONG=1`: status 2; each with 0 stage commands and no green line.

## Should fix

S1. **A part's last line no longer says which tier it ran** (`scripts/check.sh:213-216`). Before this change
    `validate` refused a part with a base, so `check.sh: part X green (not the full check)` could only be a part of the
    full check. Now the PR tier's parts end with the same words (sandbox: `check.sh: part tests-1-of-4 green (not the
    full check)` with the base set), and `test_a_part_in_the_pr_tier_ends_without_all_green`
    (`scripts/test_check_parts.py:549-557`) pins that. The tier is on the first line only (`check.sh: the PR tier,
    against ...`) and in the harness summary. Not a false green today: nothing in `scripts/` or the workflows reads the
    line, and the part names differ (N = 4 against 8) only while the two counts differ. Since the last line is what
    gets quoted as evidence, it should name the tier when the base is set.
S2. **The union proof is real for N = 4 only** (`scripts/test_check_parts.py:804-805`). For N = 1, 2, 3, 5, 8
    `by_part[n]` slices the unsplit selection itself, so "union equals unsplit" holds by construction; only
    `by_part[4]` is taken from the parts' own files. The 4 is a literal, not `pr_macos` / `pr_linux` of the table, and
    `scripts/ci_toolchains.toml:186-192` with the implementer's report invites raising the count "with no other change".
    The decision's claim "for N = 1, 2, 3, 4, 5, 8" is stronger than the test. My probe above covers 4, 8 and 1 from the
    parts' own shares, so the property holds; the test should compute every count (or the table's) the way it does 4.
S3. **`ci_profile.py parts PLATFORM --event E` takes an unknown event as the full check**
    (`scripts/ci_profile.py:288-292`, `:325-327`): `parts linux --event pul_request` prints the eight nightly slices,
    exit 0 (reproduced). `matrix` is safe (`select` refuses the event: `merge_group`, `pull_request_target`, empty and
    `foo` all exit 1, reproduced), and nothing but a test calls `parts`, so no job is affected. Refuse it there too.

## Notes

N1. `static` with an unresolvable base is green: it never asks git about the base, and the token table is skipped on
    any non-empty value. The four test parts are red on the same base, so the run is red, as the unsplit job was.
N2. The tier is decided in two places keyed on the event: the base in `ci.yml:101` and `:182`, the count in
    `ci_profile.tier_of`. Nothing at run time ties them. As the workflow stands a disagreement can only run more (a
    push with an empty base would run full-check slices with N = 4), never fewer.
N3. `validate` called directly accepts `CERASTES_LONG` empty or `2` for `static` and `tests-K-of-N` (as at 506c145d
    with no base); check.sh refuses those values before it calls the helper (sandbox: status 1).
N4. Counts differ by tree and are not errors: 10,539 test files in W, 10,575 in the main worktree (untracked tests),
    10,494 and 10,530 in the decision and the implementer's report.
N5. My first test run (without `-B`) left `scripts/__pycache__/` (three `.pyc`, git-ignored) in W. No tracked file of
    W differs from the snapshot. I left it in place; the later runs used `-B`.

## Reproduced
- `python3 scripts/test_check_parts.py` in W: 50 tests OK, 82 s.
- `python3 scripts/test_run_tests.py WiringCheckTests CiGuardTests CiProfileTests CiSelectionTests
  ProfileExclusionTests LongTierWiringTests` in W with `CERASTES_CHECK_BASE=506c145d CERASTES_CHECK_PART=static
  CERASTES_LONG=0` (the PR-tier static job's environment): 92 tests OK. The pin the implementer reported as failing
  passes in the snapshot (the patch is in it).
- check.sh and ci.yml: comments only. Matrices per event. `validate` and `runs`, old against new. The selection
  union on four change sets. The sandbox command lists for the default, the unsplit PR tier and the five PR parts.
  The refusals through check.sh. The argv each part hands the harness.

## Not reproduced / not reached
- The real `run_tests.main` with `run_one` mocked (the implementer's 10,494 / 10,530 figure): W has no build, and the
  main worktree's run would write `build/vpr`. I read `main` instead: the tier's choice is `tier.selects(f)` per file.
- Anything on GitHub: part times, the first push, macOS, the ruleset claim (no required check names the jobs).
- `test_check_parts.py` with the three variables set: I read `setUpModule` (`:906-910`, it removes them); not run.
- The whole `test_run_tests.py` (needs the front end), `actionlint`, the doc build.
- Whole-selection checks of the harness when it is handed explicit files (orphan goldens, twins, helper headers): the
  nightly's path, audited in session 6, not re-audited.

Probe scripts (scratch): `/tmp/claude-1000/s/069860729182/scratchpad/probe_q2.py`,
`/tmp/claude-1000/s/069860729182/scratchpad/probe_sandbox.py`, `/tmp/claude-1000/s/069860729182/scratchpad/probe_args.py`;
each takes W and the scratch directory (which holds 506c145d's files under `old/`) as arguments, run with `python3 -B`.
