# Audit CI2, M4.6 session 7 (re-read of the fix of Audit CI's S1, S2, S3): report 1

Auditor: soundness-auditor, read-only. Start 04:08:38 UTC, report written 04:18 UTC (10-minute box).
Audited: `git diff refs/tmp/m4.6-s7-ci refs/tmp/m4.6-s7-ci2` (f5d8258a -> 3b2a52e8; 5 files, +54 -17), in the audit
worktree W = `/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.6/build/m4.6/s7/audit-ci-wt` (HEAD = 3b2a52e8).
The advisor was not called.

## Verdict: PASS. Blocking items: none. Should fix: none. Four notes.

## The three questions

### 1. Does each fix do what its item asks? Yes, all three.
- **S1** (`scripts/check.sh:214-220`): with the base set a part ends `check.sh: part <part> green in the PR tier (not the
  full check)`; with it empty, the old words. Pinned both ways by the sandbox tests
  (`scripts/test_check_parts.py:506` the nightly's parts say nothing of the tier; `:557-560` a PR-tier part has the new
  line, not the old one, not the unsplit tier's `check.sh: green in the PR tier`, not `all green`). The claim is true
  where it is printed: check.sh and check_parts.py read the base the same way (`${CERASTES_CHECK_BASE:-}` against
  `environ.get(..., "")`, `check_parts.py:89-93`, no strip), so the line cannot say "PR tier" over a full-check run.
  The dev page (`testing.adoc:250`) and decision 0016 item 15 quote the new line; `testing.adoc:256` and item 15's
  line 217 keep the nightly's.
- **S2** (`scripts/test_check_parts.py:824-839`): no count slices the unsplit selection any more. For every N of
  {1, 2, 3, 4, 5, 8} united with the table's four counts, every part's selection is `PrTier.selects` over
  `cp.select_tests(part)`, compared with the selection over all non-long tests; the sum of sizes rules out a test in
  two parts. The counts are read from `ci_toolchains.toml` (`:787-791`; a missing key is a KeyError, red).
- **S3** (`scripts/ci_profile.py:327-328`): `parts PLATFORM --event E` calls `select` first. Reproduced:
  `pul_request`, `merge_group`, `pull_request_target`, `foo` and the empty string: exit 1, stdout empty,
  `no selection for the event`; `push`, `pull_request`: static + 4 slices; `schedule`, `workflow_dispatch` and no
  `--event`: static + 8 slices. Pinned at `test_check_parts.py:742-751`, with `matrix` refusing the same five.

### 2. Does the fix open a path to a green part that skipped what it owns, or change the default check.sh, the nightly or Windows? No.
- check.sh, comments removed, differs from f5d8258a in one hunk only: the `printf` inside `if [[ -n "$part" ]]`, after
  the last stage and the two tree reports, became an if/else of two `printf`s (reproduced with `diff` of the two
  revisions without `^\s*#` lines). No stage, no gate, no exit status changed. With no part (the default run, the
  unsplit PR tier, Windows) the hunk is not reached; with a part and no base (the nightly) the else branch prints the
  old line byte for byte. `pr_base` is always assigned (`check.sh:35`), so `set -u` is safe.
- The wiring guard of check.sh accepts the new text: `python3 -B scripts/test_run_tests.py WiringCheckTests
  CiGuardTests CiProfileTests CiSelectionTests ProfileExclusionTests LongTierWiringTests` in W with
  `CERASTES_CHECK_BASE=506c145d CERASTES_CHECK_PART=static CERASTES_LONG=0`: 92 tests OK. `all green` is still printed
  by one line only.
- ci_profile.py's two new lines are inside the `parts` subcommand with `--event`; `matrix`, `load`, `select`, `tier_of`
  are untouched. Matrices reproduced in W: push and pull_request 5 + 5 + 1 = 11 jobs (static, tests-K-of-4, one
  unsplit Windows entry); schedule and workflow_dispatch 9 + 45 + 1 = 55 (tests-K-of-8): the figures of Audit CI.
  Nothing but tests calls `parts` (grep of scripts/ and .github/).
- Nothing in scripts/ or .github/ reads a part's last line (grep): the wording decides nothing.
- `ci.yml`, `ci-wsl.sh`, `check_parts.py`, `run_tests.py`, `ci_toolchains.toml` are not in the diff.

### 3. Is S2's test now non-vacuous? Yes; it fails when a part drops, or doubles, a test the tier selects.
Mutation probe, in-process, nothing written to W (`cp.select_tests` patched; the one test method run per mutant):

| mutant | result |
|---|---|
| none (baseline) | passes |
| a test of the PR sample dropped from its part, N = 8 | fails, the 5 change sets at n=8 |
| the same, N = 4 | fails, 5 subtests at n=4 |
| the same, N = 5 | fails, 5 subtests at n=5 |
| the same, N = 1 | fails, 5 subtests at n=1 |
| a sampled test put in a second part, N = 4 | fails (the sum check), 5 subtests |
| table read as `pr_linux = 6`, no mutant | passes (6 is then computed) |
| table read as `pr_linux = 6`, a sampled test dropped at N = 6 | fails, 5 subtests at n=6 |
| a sampled test dropped at N = 6, the table as it is | passes: 6 is not a count under test (expected) |
| a test no change set selects dropped, N = 4 | passes (expected limit, see N1) |

The N = 8, 5 and 1 rows are the ones the old test could not fail (it sliced the unsplit selection). The table row
shows that raising a count in the toolchains file tests the new count.

## Notes (none blocking, none asked to be fixed in this round)

N1. The union test sees only tests some change set selects (the sample, the doc examples, the changed ones). A dropped
    test outside them passes it; that case is caught elsewhere and at run time: with the same mutant `cp.verify([4])`
    reports 2 problems and `run_tests_of` returns 1 for all four parts (`... is in no part`, rt.main mocked to 0;
    reproduced). So no green part.
N2. Both sides of the union test use the same `tier.selects`, one test at a time; the test shows the partition of the
    selected tests, not that `run_tests.main` makes the same choice when handed files. The implementer says so; Audit CI
    read `main` for it. Not re-audited here.
N3. `scripts/test_check_parts.py:829`, `assertTrue(self.table_counts() <= set(counts))`, is true by construction
    (`counts` is built from the union one line above). Harmless; it proves nothing.
N4. `ci_profile.py parts bsd --event push` (an unknown platform) prints nothing and exits 0 (`.get(argv[1], [])`,
    as before the fix; outside S3). `windows` legitimately has no parts, so the two are not told apart. No job calls it.
    Style only: decision 0016 line 237 runs past the file's line width.

The two caches of `PrTierPartsTests.setUpClass` (`helpers_included`, `Path.resolve`) are class-scoped: after
`doClassCleanups` `Path.resolve` is the original again (checked). The mutants above fail under the caches, so the
caches do not hide a difference between parts.

## Reproduced
- `python3 -B scripts/test_check_parts.py` in W: 50 tests OK, 91 s.
- The 92 guard tests of test_run_tests.py in the PR-tier static job's environment: OK.
- S3's refusals and acceptances by hand (9 events, plus wrong argument counts: usage, exit 1).
- check.sh non-comment diff; matrices per event; the mutation table; the run-time guard of N1.

## Not reproduced
- check.sh's own stub-sandbox old-against-new comparison over 8 environments (the implementer's): I relied on the
  one-hunk diff and on the sandbox tests of the suite, which ran.
- The whole `test_run_tests.py`, the doc build, shellcheck, anything on GitHub.
- The 10,494-test `run_tests.main` comparison quoted in the decision (as in Audit CI: W has no build).

Probe (scratch): `/tmp/claude-1000/s/069860729182/scratchpad/probe_ci2_s2.py W` (python3 -B, about 5 minutes);
log of the suite: `/tmp/claude-1000/s/069860729182/scratchpad/ci2_tests.log`. No process of mine is running.
