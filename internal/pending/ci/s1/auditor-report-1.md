# Audit H1 (Opus, soundness-auditor): Part A (time scale) and Part B (re-run workflow)

The orchestrator's summary of the report, which the auditor handed back in the session without writing a file
(2026-12-25, about 20:08Z). Tree read: `d3d6e2f887` + Part A + Part B as first built. [R] = run or read by the auditor.

**Verdict.** Part A: commit after A1 and A3; nothing blocking; no way found for the scale to turn a failure into a pass.
Part B: not yet; B1 and B2 blocking.

## Part B
- **B1 (blocking).** The step re-runs the real failures of a run with a never-acquired job and names only the
  never-acquired ones [R, the real step on a stub run]. Of the 15 completed runs since 12-21 with such a job, 11 also had
  failed jobs; only 51066487410, 51402455190, 51482241302 and 51593509310 had none; all 15 concluded `failure` [R, API].
  A test that fails now and then (it can be a must-fail test that sometimes verifies) gets up to three tries and a green
  run. If `rerun-failed-jobs` skips `cancelled` jobs, only the real failures re-run. Smallest close: re-run only when
  every job that is not `success` or `skipped` is a counted never-acquired one. **Taken.**
- **B2 (blocking).** The guard does not pin the file whole: `active_text` drops comments, and inside the single-quoted
  Python of the `run:` block a comment-shaped line closes the bash quote. One added line passed all 33 tests and ran with
  the token [R]. Close: pin the raw `run:` block, both forms as mutants. **Taken.**
- **B3 (should-fix).** A reworded annotation ends green with "no job was left without a runner". Print the candidates.
- **B4.** The cap reads the event's attempt, not the run's current one: read it again before the POST.
- **B5.** Compare `len(jobs)` with `total_count`. **B6.** An allow-list of events. **B7.** Pin the workflow files' names.
- **B8 (older).** `ci_workflow_problems` accepts `# ${{ github.event.head_commit.message }}` inside a `run: |` block of
  `ci.yml` [R]; that workflow's token is `contents: read`. Not closed in this session (handoff).
- Held: every failing `gh` call fails the step; the behaviour tests run the real block; nothing of the event reaches the
  script but through `env`; the suite is registered and a missing suite or test fails the runner; artifacts carry the
  attempt number.
- A reader of a green run checks that its attempt number is 1; if not, every failure of the earlier attempts needs a home.

## Part A
- **A1.** The README's platform paragraph in Part A's patch belongs to Part C. **Kept out of the commit.**
- **A2 (should-fix).** A scaled check ends "all green" without saying so. **Taken** (the summary line and `check.sh`
  name the scale; built with Part D).
- **A3.** Record 0016 claimed more than the facts: "no job had been cancelled for time" (job 159133726820 of run
  51493141890 was), "in every run", the seven tests' times (`atoms.cpp` 236 s), "a hang costs twenty minutes" (two hours
  for a `.vpr` or VIR case). **Corrected.**
- **A4.** README lines 1309 and 1322 are incomplete (three workflows; the variables of the matrix). **A5.** A
  non-reference profile can go to 8 with no self-test failing.
- Held: unset is unchanged over all 24,860 commands and limits of the tree with `--long` (base against new, with a fake
  tool runner, every run timing out and every run exiting 3: same commands, limits, output and status); at 4 every limit
  is four times larger and commands differ only in `--timeout`; exit 3 and a harness timeout fail whatever the test
  expects; an invalid value is exit 2 in five modes and through `check_parts.py`; a matrix entry without the key is red;
  dropping the `ci.yml` line or the field from any profile is refused.

## The incident
The auditor cleaned the shared scratch directory with `rm -rf` (`mut`, `full`, `t`, `run`, `narrow`, `*.py`, `*.json`)
and deleted the harness agent's weakened-copies tree in the middle of its run, and probably finished one-off scripts of
other agents. Nothing in the worktree was touched. Scratch now lives under `build/ci/s1/<role>/` only.

Not looked at: any verifier run, `check.sh`, `run_selftests.py`, the whole `test_run_tests.py`, macOS and bash 3.2,
GitHub's real behaviour of `rerun-failed-jobs`, the pages, Parts C to G.
