# edg-fork-1010: the one fix on today's pins (question 1010 (c))

Read `$S/briefings/common.md` first (`S=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m5b/build/m5b/s1b`). Your worktree: `/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m5b-fork-1010`.
Scratch and builds: `$S/1010/`.

**Why.** EDG drops a contract silently from a later declarator (`internal/pending/m5b/record-drafts.md` 1 in the cerastes worktree), and a wrong program verifies. The fix
(`dec7d447a6`) stands on the upstream merge, which cerastes cannot pin yet. The owner chose to pin a branch of today's pin with only this fix. The cherry-pick has the same `src/` lines; nothing has been built or run yet.

**Do.**
1. Build EDG's stock configuration (`$S/tools/edgbuild.sh <worktree> <build>`) at four commits: `f6ef17b29e` (the pin), `76cfd06573` (branch `cerastes-1010`), `0fb5ec0fc8` (M4.7's pin), `23c58997bf` (branch
   `cerastes-1010-fntype`, checked out in your worktree now). Use detached worktrees under `$S/1010/wt-*` for the others (`git -C /home/matt/Documents/cerastes/edg-compiler worktree add --detach`), and remove them at the end (`git worktree remove`).
2. At each fixed commit against its parent: the four tests `tests/tests/changes/GH-decl-list-attrs*.sft.c[pp]` fail on the parent (say which cases) and pass on the fix; every `GH-*` test file of `tests/tests/changes` that names `r_` attributes
   gives the same before and after (`sft2.py`; also with `CPP=1` for `cpfe-cp`; list every change). A recording that does not match at the fix is a finding: compare with the tip `7ca74c058a`'s before you touch it; a re-recording needs a named cause.
3. The typedef series and the fix meet in `cerastes-1010-fntype`: write probes for a leading contract on a typedef with several declarators (`[[test]] typedef int f(int), g(int);`, `typedef int f(int), g(int);` with the attribute behind each), in the
   edg:: test attributes that carry `RAF_TYPEDEF_FUNCTION_TYPE`, and compare with the tip `7ca74c058a` (its worktree is `m5b-fork`; a stock build of it: `$S/1010/tip`, or session 1's under `build/m5b/s1` if one is left). The three must agree.
4. Report 1 (`$S/edg-fork-1010-report-1.md`): outcome, the case lists, any difference. If a source or recording change is needed, propose it and stop; commit nothing unasked.
