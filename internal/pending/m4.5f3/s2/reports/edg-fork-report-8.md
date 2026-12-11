# edg-fork report 8 (session 2, instance #3): n3, the second merge, the suites at the merge

Written 2026-12-11 about 05:40 UTC. [R] = I ran or read it. Nothing pushed, no rebase, no force, no trailer; the clone's own checkout (`219`) untouched, the temporary worktree removed.

## 1. Outcome
- **Series tip `cerastes-ghost` = `f6ef17b29e`** (two commits over `0fa3058b43`: n3 and its recording).
- **Fork `cerastes` = `f60b5cabed`**: a merge commit (parents `53fc340af0` and `f6ef17b29e`), made with `git merge --no-ff` in the temporary worktree `build/m4.5f3/s2/edg-fork/merge-wt` (checked out on `cerastes`; removed and pruned; `git worktree list` is now the clone on `219` and `m4.5f3-fork`). **No conflicts.** Message: "Merge the series cerastes-ghost: the fixes of Audits F and F2 (spec-only operator functions, using-declarations by kind). [GH #?]", no trailer. Diff against the first merge: 278 files, +3305 -16 (the series' fixes, tests and recordings since `a338c80771`; `src/` 18 files +628 -15).
- **Pin guard** [R]: `git merge-base --is-ancestor` is true for `cerastes-ghost` -> `cerastes` (`f6ef17b29e`), for the first merge `53fc340af0` -> `cerastes`, and for the pin `f0ed5525af` -> `cerastes`. **The suites at the merge are exactly the first merge's known 9 and 6.**

## 2. n3 (Audit F3), commits `40a3fe7915` and `f6ef17b29e`
`attach_spec_only_attribute`: the using-declaration check now precedes the operator check, so `using M::operator==` in ghost code gets "was declared before: spec-only code cannot declare it again or name it in a using-declaration" (the operator message was right in outcome and wrong in reason). Test `GH-spec-only-using` case 11 (`cases:11`): fails on the parent (regex: the old message) and passes at the tip in `cpfe` and `cpfe-cp`, with and without code generation, under the harness's flags; through the cerastes front end (`cfe_tests.py`, probe edits applied and reverted): `-using` 11 of 11, `-operator` 8 of 8 [R]. Whole series, four modes, tip against the parent `bins/c23`: only that case differs. Recording `f6ef17b29e`: `edgy -W` on the box at `40a3fe7915` (label `rec8`, 24 jobs, exit 0): `default.11.1.txt`, `default.11.matches.txt`, and the ten `matches` files of cases 1 to 10 (their regular expression has the new line); nothing else changed.

## 3. Series' tests at the merge [R]
A local build of the merge (`merge8-build`, clang-21 Debug, ASan off, `cpfe` and `cpfe-cp`), all 54 `GH-spec-only` test files, four modes, the harness's flags: only the known residue (the runner's misreading of `empty-decl-c`, and in the two `cp` modes `block-ok`, `block-ok-c`, `file-ok`, `file-ok-c` at rc 4 = REQUIREMENTS NOT MET, as recorded in `edg_x86_64_cp/changes.log`).

## 4. Suites at the merge (once; box, 24 jobs, `suite` label `merge8`, commit `f60b5cabed`, started 05:20 UTC, finished about 05:37 UTC, `edgy` exit 0) [R: `~/cerastes-edg-suites/runs/merge8`, `cmp_run.py`]
- `edg_x86_64`: **9**: `GH-postfunc-subst-error` cases 10, 11, 14 (`PASS--OUTPUT MISMATCH`); the three coroutine tests (`gnu/cpp/coroutines/pr106188`, `torture/lambda-04-templ-parm`, `torture/pr115905`); `edg/gnats/21769`; `cwg1835` (NEW); `cwg2881` (ABORT -> ABORT--OUTPUT MISMATCH).
- `edg_x86_64_cp`: **6**: the three coroutine tests, `gnats/21769`, `cwg1835`, `cwg2881`.
- Everything else equals the expectations (changes 89 vs 86 non-PASS in `edg_x86_64` = the three; imported 9073/9041; regressions 4/9; edg 84/238; cwg 152/154; stdlib 3/3). **No `GH-spec-only` test is among the differences** (0 non-PASS in `edg_x86_64`; in `_cp` only the REQUIREMENTS NOT MET lines that the expectations already list).

## 5. Box and local hygiene
Zombies on the box: 0 before the recording run, 0 before the suite run, 0 after. Containers: only the box's own (`cerastes-vlibc-shim`, `cerastes-vlibc-shim-ref`, `fedora`, an exited old one); none of mine. No `edgy` process left. The box's run directories (`rec8`, `merge8`) and bundles (`inc-rec8`, `inc-merge8`) stay in `~/cerastes-edg-suites/`. Local: no process of mine; `m4.5f3-edg` clean (probe edits reverted).

## 6. For the pin move
The cerastes side moves `third_party/edg` to `f60b5cabed` after the owner pushes `cerastes` (the fork's `cerastes` and `cerastes-ghost` are local, not pushed): `git -C ~/Documents/compiler push cerastes-verifier cerastes` (and `cerastes-ghost` if the owner wants the branch). `internal/upstream/attribute-registration.md` §5.15 has rows S30 to S33 and the merge (uncommitted in the main worktree).
