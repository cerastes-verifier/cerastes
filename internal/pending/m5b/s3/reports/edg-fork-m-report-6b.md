# edg-fork-m-2, report 6b (2026-12-24 05:58Z): Run T4, the recordings, the final changes run, the measure

## Outcome
**Final tip: `cerastes-m5b` = `3518413b561963f4d764b236db7eaad422b85de8`** (worktree clean, not pushed, no trailer).
Run T4 is as expected, the recordings are committed, and `changes` at the final tip differs from the expectations in
**0** entries in both configurations.

## Run T4 at `6cf63d29dd` [R: `$S/m/edg-suites/runs/T4`: `cmp.txt`, `gh.txt`]
- Six suites, `edg_x86_64` and `_cp`, 14 jobs, about 15 minutes (05:39Z to 05:54Z).
- Run J's six and five differences, outputs equal to run J's in all 12 cases (`boxcmp.py`).
- Besides them only the new tests: 109 cases per configuration without a recording, of which under `_cp` two are
  `REQUIREMENTS NOT MET` (the own-text pair, after the header fix).
- `GH-spec-only-inst` 7 matches again.

## The recordings: `3518413b56` [R: run RW2, `edgy -W` at `6cf63d29dd` on the 24 new test files]
- 212 files in the 24 `.rto` directories, and two lines in `edg_x86_64_cp/changes.log`.
- One override: `.GH-spec-only-mixed-friend.rto/edg_x86_64_cp.6.*` (the generating back end names the function `N::h`,
  the other `N::h(Tag)`; same line, same error).
- `-W` re-sorted `changes.log` again: the file is the old one with the two lines inserted.

## `changes` at `3518413b56` [R: run V2]
0 differences in both configurations. GH cases: `edg_x86_64` 1612 of 1612 `PASS` (253 files), `_cp` 1418 of 1418 (222).

## The measure of the three new families [R: runs `N-*`, `measure2.txt`]
`GH-spec-only-mixed-friend*`, `-block-extern*`, `-using-name*` (7 files, 33 cases): all `PASS` in the five other
configuration pairs, `edg_legacy` included.

## Without Microsoft extensions [R: `$S/m/nomsft3`, script `m/edgbuild-nomsft.sh`]
No preset turns them off, so: a full native build (clang 21, `cpfe` and `cpfe-cp`) of `6cf63d29dd` with
`-DMICROSOFT_EXTENSIONS_ALLOWED=0 -DCPPCLI_ENABLING_POSSIBLE=0 -DCPPCX_ENABLING_POSSIBLE=0
-DREAD_CPPCLI_PORTABLE_ASSEMBLIES=0` (the last three are demanded by `lang_feat.h`): **it builds, 0 warnings**; `cpfe`
refuses `--microsoft`, and the 24 new test files pass on it (`tools/sft2.py`).
Not tried: the same build of the parent or of upstream.

## One thing to know about the removal of files
A command of mine that removed my own untracked recordings from the suite clone was refused by the harness's safety check
(a variable path in `rm`), and with it the edits it also held; my one-line hand-back after it claimed them done. I then
made the edits, and removed the 144 files (all in `.rto` directories of `m/edg-suites/tree`, saved in
`m/recordings/`) with the form the check names as safe.

## Left
- No process and no container of mine is running. Image `ghcr.io/edgcpp/dev-env` kept (4.387 GB).
- Kept: `m/edg-suites/`, `m/tip1-bin`, `m/tip2-bin`, `m/base-bin`, `m/upstream0033/`, `m/nomsft3/`, `m/recordings/`.
- Not run: clang4 (nothing of ours since the small reads before 05:00Z), a documentation build.
