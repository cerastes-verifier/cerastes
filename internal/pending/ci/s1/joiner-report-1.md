# joiner report 1

[R] = read or run by me in this session; [I] = inferred.

## Result
- [R] Branch `join-ci-s15`, worktree `W/build/ci/s1/join-wt`. Final head: **994d35924bf54655c45267594774710ff5db8b06**.
- [R] Merge 1: eb98c6efed001ae79014a4e94179058388c540a7 = cb7bdb8383 + f2e388f863. One conflicted file, one hunk (`scripts/viper_mutate.py`, `load_case`).
- [R] Merge 2: 994d35924b = eb98c6efed + 3ca6d8bc9e. One conflicted file, one hunk (`internal/notes/m8.md`, end of file).
- NEEDS A RULING entries: none.
- [R] Conflict list for S15's session: `W/build/ci/s1/join/conflicts.md`.
- [R] `git diff 3ca6d8bc9e..994d35924b` is 460 files, 29115 insertions, 800 deletions, the same figures as S15's own diff from the merge base.

## Resolutions
- [R] `viper_mutate.py`: S15's widened condition and message, `ci`'s `Counts()`. The sides changed adjacent lines.
- [R] `m8.md`: both appended sections, S15's first.
- [R] S15's new freeze classes need no edit for `ci`'s counts: they judge through the same `mutate_case`/`judge`, and no S15 line builds a set of errors.
- [I] S15's freeze survivor numbers measured with set comparison may be too high under counts.

## Ran
Listed with results in `conflicts.md`, "Checks" under each merge. All that completed passed. Logs: `W/build/ci/s1/join/*.log`.

## Not run or not completed
- [R] `test_lint_mutate.py` (no output) and `test_lint_viper.py` (1862 passes and skips, no failure) stopped by me, by their process ids.
- [R] No build, no C++ compile, no Silicon or test-file run, no doc build, no `check.sh`, no `scripts/format.sh --check`.
- [R] `RealDriverTests` not run (needs `build/cerastes`).
- [R] No `counsel` call.

## Note
- [R] One `py_compile` command of mine wrote a file `-cx` into its working directory, the main checkout, and the same command removed it; `git status` of the main checkout was clean afterwards.
