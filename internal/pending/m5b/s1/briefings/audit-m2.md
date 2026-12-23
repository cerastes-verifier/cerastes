# Audit M2: the merge of upstream's main (5f9fcbce53) into the fork (time box: 90 minutes)

You are the soundness-auditor. Read `/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m5b/build/m5b/s1/briefings/common.md` for the paths; you write nothing in any repository. Write your report to
`/tmp/claude-1000/s/398352668150/scratchpad/audit-m2/report.md` (your only writable directory), growing it as you go, and hand back its path, the verdict and the blocking items.

**What is audited.** The merge commit on the branch `cerastes-m5b` (worktree `/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m5b/../m5b-fork`) and its fix-up commits: `git -C $C log --oneline c7c4769bca..cerastes-m5b
--first-parent`; the resolutions as the merger wrote them, `/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m5b/build/m5b/s1/merge-resolutions.md`; the merge as git sees it, `git -C $C show --remerge-diff <merge>`. The four older merges are
Audit M1's (`/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m5b/build/m5b/s1/auditor-report-m1.md`): do not read them again, but check that what M1 found is settled.

M1's verdict: no blocking item; its items 1 to 3 (the destructor override, spec-only code in a statement expression, C generation of a spec-only aggregate) are known, not reachable by cerastes and pinned with homes in `$W/internal/notes/m5b.md`, "Open audit findings": do not spend time on them. M1 did not read in full: `expr.c`, `exprutil.c`, `statements.c`, `overload.c`, `templates.c`, `class_decl.c`, `lookup.c`; clang mode was not probed: **put your time there**, and probe in cerastes's modes (`--c++20 --clang_version=210108`, `--c23 --clang_version=210108`).
Run M (EDG's suites on the merge) has not run yet: another session has the box. The merge has no fix-up commit so far.
**Question 1.** Is every fork rule still reached on every path the 50 upstream commits changed (Audit M1's five rules, `/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m5b/build/m5b/s1/briefings/audit-m1.md`)? A merge without a textual conflict can disarm a rule:
read upstream's side of the 20 files both sides changed (`/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m5b/internal/notes/m5b.md` F1), `interpret.c`, `overload.c`, `templates.c`, `statements.c`, `decls.c`, `expr.c` first. The merger's list of silent
overlaps is a claim to test.
**Question 2.** Table T-U (`/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m5b/build/m5b/s1/il-analyst-report-1.md`, `/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m5b/internal/notes/m5b.md` "What upstream changed for cerastes"): is there a construct upstream added since `ec2f12cffa` in which a registered
attribute (a contract), a ghost statement (spec-only code) or a spec-only name is now accepted where no fork rule and no cerastes refusal sees it? The fork worktree has the merged
sources; cerastes's readers are in `/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m5b/src/backend/`. Such a construct is **blocking**: name the program, and say whether the fork can refuse it now or the pin move owes a named refusal.
**Question 3.** The fix-ups: is each changed recording caused by the upstream commit it names, and is each one still a test of what it tested?
You may run probes with the merge's stock build (`/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m5b/build/m5b/s1/m/stock/bin`; copy the binary to your directory first, note the time):
`CPFE_DIR=<dir> EDG_TREE=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m5b/../m5b-fork /home/matt/Documents/cerastes/cerastes/.claude/worktrees/m5b/build/m5b/s1/tools/pr.sh <file> [options]`, one at a time (other agents share the machine).
Report: numbered, file:line, severity (blocking / should fix / note), what you reproduced, what you did not look at. Never call the advisor.
