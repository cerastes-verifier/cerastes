# edg-fork report 3 (M4.7 s3, phase 2): T5, the merge and its suites; the fork's `cerastes` is now `c7c4769bca`

**Outcome: done, no STOP.** The fork clone's `cerastes` is at `c7c4769bcae0134608bb1132b0309131f9204ea8` (fast-forward,
unpushed, 6 commits ahead of `cerastes-verifier/cerastes`). The two 64-bit suites at that commit show only that branch's
own known differences (`edg_x86_64` 9, `edg_x86_64_cp` 6). The pin is not moved (Part E). [R]

## 1. T5 [R]
- `0fb5ec0fc83e8b99b1314204eaf75c4fa546ac50` on `cerastes-fntype`, tests and recordings only (79 files, nothing under
  `src/`), author Matt Borland, no trailer. Message says "This pins refusals that hold".
- `GH-typedef-fn-decl-err-c` (C23, 17 cases), `GH-typedef-fn-decl-err` (C++20, 16 cases),
  `GH-typedef-fn-redecl-bind-err` (C++20, 5 cases: `r1.cpp` 13, 14, 16, 22, 21). C++ has no compound literal or
  `_Generic` case (C only); it has a static data member, a trailing return type and a `reinterpret_cast` instead.
- Every case gives exactly one diagnostic, on its own line, with the parent's front end (59c521cb6e, local) and in the
  recordings (`edgy -W` on the box, run `rec5`, both 64-bit configurations, 24 jobs, exit 0; no existing recording or
  expectation file changed).

## 2. Upstream note [R]
`internal/upstream/attribute-registration.md` section 5.16 (uncommitted in `$W`, yours to commit): T5's row and test
names; the copies of the routine entry that keep the list (S1); the four merged lookups (S2's two added). Those two
paragraphs restate Audit F's findings; I did not re-run its probes. I also narrowed "a function declared with the
typedef does not get them" to a non-member function that is then defined (S1: a member function has them).

## 3. The merge [R]
- `c7c4769bca`, `--no-ff` of T5 into `f60b5cabed`, "Merge the series cerastes-fntype: ...", no trailer; no conflict.
- `src/attribute.c`, `src/declarator.c`, `src/decls.c`, `src/decls.h`, `edg_x86_64_cp/changes.log`: for each file the
  set of added and removed lines of each side against the base (`f6ef17b29e`) equals that of the merge against the
  other parent, and I read the series' merged hunks. Both sides' changes stand.

## 4. Suites at the merge [R]
- Box, `./run.sh merge10 c7c4769bca... 64 24 changes,regressions,imported,edg,cwg,stdlib`, clean build, `edgy` exit 0,
  15:49:34Z to about 16:02Z; `cmp_run.py` outputs in `~/cerastes-edg-suites/runs/merge10/cmp-<config>.txt`.
- `edg_x86_64` TOTAL 9: `cwg1835`, `cwg2881`, `edg/gnats/21769`, three coroutine tests, `GH-postfunc-subst-error`
  cases 10, 11, 14. `edg_x86_64_cp` TOTAL 6: the first six.
- `GH-typedef-fn*`: all 14 test files ran in both configurations. `edg_x86_64`: all pass. `_cp`: 12 pass, 2
  (`GH-typedef-fn`, `-result`, which need the IL display) are `REQUIREMENTS NOT MET` as the expectation file records.
- No recording differs by upstream's `il_display` change, so no commit on top of the merge.
- Extra: the same known-mismatch tests run at `f60b5cabed` (run `base9`) give byte-identical result files to the
  merge's, so none of them hides a change.

## 5. The move [R]
- Before: clone on `cerastes`, `f60b5cabed`, `git status` empty. `git merge --ff-only c7c4769bca...`; after:
  `c7c4769bca`, clean. `cerastes-fntype` (`0fb5ec0fc8`) and the pin `f6ef17b29e` are ancestors.
- The temporary worktree `edg-fork/merge-wt` removed, pruned; worktrees left: the clone and `m4.7-fork`.
- `$W/third_party/edg` had no `fork-local` remote (its own module directory): I added it
  (`git remote add fork-local /home/mborland/Documents/compiler`, as `scripts/edg_tree.py` says to) and fetched.
  `fork-local/cerastes` = `c7c4769bca`; the submodule's HEAD stays `f6ef17b29e`, clean.
- **For the handoff:** the owner pushes the fork before cerastes:
  `git -C ~/Documents/compiler push cerastes-verifier cerastes`. Nothing was pushed.

## State left
- Box: container `m4.7-s3-edg` stopped, not removed (`docker start m4.7-s3-edg`); no other container or process of
  mine; no zombie at 16:05Z. Kept: `~/cerastes-edg-suites` (9.8 G), `~/cerastes-m4.7` (13 G with `base` and the series
  clone `compiler`, still at 59c521cb6e); the baseline is `base/build/m47s3/base-*`, the lane's `env.sh` is the pin's.
- **For Part E:** pin T5, `0fb5ec0fc8` (as your briefing says), not the merge. T5 differs from `59c521cb6e` only under
  `tests/` (`git diff --name-only` outside `tests`: empty), so phase 1's "no difference" covers it, and it is contained
  in the fork's `cerastes`. The merge commit `c7c4769bca` also holds upstream main (`6cd339c21f`, which the pin does not
  have; question 579: that merge is M5b's): a pin there would not be covered by phase 1.
- Local: no process of mine. `.claude/worktrees/m4.7-fork` and its `build/` are left.
