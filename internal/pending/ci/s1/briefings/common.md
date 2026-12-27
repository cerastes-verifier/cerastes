# Rules for every agent of the CI side session (2026-12-25)

- **Session and plan.** The CI side session of cerastes. The approved plan is
  `/home/matt/Documents/cerastes/cerastes/.claude/worktrees/ci/.claude/plans/ci-side-green-ci.md`: read "Context", your
  part under "The work", and "Agents and files". `CLAUDE.md` of the repository applies (its invariants above all).
- **Worktree.** `W=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/ci`, branch `ci`. Work only there, with
  absolute paths and `git -C $W`. Never `cd` into another worktree or into the main checkout. Other sessions are live in
  the sibling worktrees `s14` and `s15` and in the main checkout: read nothing into them, change nothing there.
- **Files.** You edit only the files your briefing lists as yours. If another file must change, do not change it: say
  in your report which file, which lines and why, and go on with the rest. New files of yours: `git -C $W add -N <file>`.
- **Git.** Never commit, stash, reset, restore, checkout, rebase or push; never `git add` beyond `add -N`. The
  orchestrator cuts every commit.
- **Tests' expectations.** Never change an `expect:` line of an existing test (invariant 1). If your work seems to need
  it, stop that item and report.
- **The build.** The worktree's first build is done when `$W/build/ci/s1/bootstrap.log` ends with `bootstrap exit 0`.
  Until then do only what needs no binary. Never run `scripts/bootstrap.sh`, `scripts/check.sh` or
  `scripts/run_selftests.py` (it rebuilds `build/`), and never the whole `python3 scripts/test_run_tests.py`: run the
  classes you name (`python3 $W/scripts/test_run_tests.py <Class>` or `<Class>.<test>`). If you change C++ you rebuild
  with `flock $W/build/ci/build.lock cmake --build $W/build/cmake -j 8` (only the edg-backend agent changes C++).
- **The machine is shared** with a live session. Your share of verifier runs (a `cerastes verify`, a Silicon JVM, a
  `run_tests.py` or `viper_mutate.py` worker each count as one) is in your briefing; pass it as `-j`/`--jobs`. Never a
  bare `&` loop. One `run_tests.py` runner at a time for you. Run every Silicon-backed command through
  `$W/build/ci/s1/memrun <command...>` (a memory-limited slice; a whole runner with workers: `MEM_ONE=24G
  $W/build/ci/s1/memrun python3 ...`). After any run you stop or that times out, look at `ps -u "$(id -u)" -o
  pid,ppid,pgid,etimes,args | grep -E 'silicon|z3'` and kill only what is yours (your worktree's paths), by process group.
- **Questions.** How to build what the plan and your briefing say: you may ask the Opus agent `counsel` yourself, at
  most twice (give it the plan's path, your question with its facts and file paths, the options, what you would do, and
  a report path `$W/build/ci/s1/counsel-<role>-<n>.md`). What changes scope, rule text, soundness or an `expect:`
  line is not counsel's and not yours: report it to the orchestrator and go on with what it does not block.
- **Style.** Python and shell in the style of the file you edit. `.github/workflows/*.yml`, `scripts/check.sh`,
  `scripts/ci*.sh`, `scripts/ci_toolchains.toml` and `scripts/ci_profile.py` hold printable ASCII, tab and newline only
  (a self-test enforces it). No comment on a line with a brace in C++ (0051).
- **Reports.** Keep a state file `$W/build/ci/s1/<role>-state.md` (what is done, what is next, what you found) and
  write each report to `$W/build/ci/s1/<role>-report-<n>.md` as well as handing it back. A report says: what you
  changed (files, functions), every command you ran with its result (the last lines, exit status), what you did not run,
  what you are unsure of, and anything outside your files that must change. Mark each claim [R] (read or run by you in
  this session) or [I] (inferred). Do not report a check as passed that you did not run.
- **Scratch files** (added 20:10Z after an incident): keep every scratch file under `$W/build/ci/s1/<role>/`, never in the shared
  `/tmp/.../scratchpad`. Never delete anything outside your own directory: an agent cleaned the shared directory with
  `rm -rf` and took other agents' files in the middle of their runs.
