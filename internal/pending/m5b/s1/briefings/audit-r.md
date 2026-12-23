# Audit R: fork commit R (one round, 60 minutes)

You are the soundness-auditor. Read `/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m5b/build/m5b/s1/briefings/common.md` for the paths; you write nothing in any repository. Write your report to
`/tmp/claude-1000/s/398352668150/scratchpad/audit-r/report.md` (your only writable directory), growing it as you go, and hand back its path, the verdict and the blocking items.

**What is audited.** The commits `c7c4769bca..m5b-r` (`git -C $C log -p`), their tests, the pending-change note and `ext_intf.rst`, against the rule text (the plan `/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m5b/.claude/plans/m5b-edg-fork.md`
§2, "R1", "R2"), the lane's table `/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m5b/build/m5b/s1/r/table-TR.md` and its reports `/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m5b/build/m5b/s1/edg-fork-r-report-*.md`.
The three commits: `5a68cb29c4` (R1), `37a500b974` (R1: which errors count), `e1d13e0be3` (R2). The lane's report 2 lists what it did beyond its proposal: the preliminary type substitution of the lambda is
skipped for attribute lambdas (can a failure that only that substitution found be lost now?), and a requires-expression in such a lambda is refused, satisfied or not, because the rescan has no template arguments and took every
one as satisfied (concept-ids are said to be right: check that, also inside a requires-clause, `if constexpr`, a nested lambda, a local class, a call's `noexcept`; a wrong value here is a contract that silently says something else: blocking).
For two instances of one bad template the front end does not repeat an identical diagnostic: check that no *accepted* program (exit status 0) holds a failed substitution, in particular when the first error was in another
declaration, was demoted by `--diag_warning`/`--diag_suppress`/a diagnostic pragma, or was given while scanning a header.
**The question.** Does any shape of a lambda (or of anything else that is scanned again for an instance) in a registered attribute's argument still reach an instance's IL with an error node or an error type and
without a diagnostic? Try the shapes T-R lists and the ones it does not: nested lambdas, a lambda inside a requires-expression or a conditional operand, a lambda in a default argument of the called
function, a pack, a capture by copy of a pack, `decltype(auto)`, an attribute on the lambda itself, a member template of a class template, an explicit specialization, a virtual or inherited member. Is the failure detected in
the rescan's own error state (as the rule says) and not only by a walk? Can a suppressed error leave a count or a flag behind that silences a later real error (R1's suppression restored too widely)?
Is an accepted form refused now (a false refusal: should fix)? Is the argument one error in every case?
A finding through which cerastes could verify a wrong program (a contract that changed meaning silently, a refusal that no longer fires) is **blocking**; an over-refusal is a should-fix.
You may run probes with the lane's stock build (`/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m5b/build/m5b/s1/r/stock/bin`; copy the binary to your directory first): `CPFE_DIR=<dir> EDG_TREE=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m5b/../m5b-fork-r /home/matt/Documents/cerastes/cerastes/.claude/worktrees/m5b/build/m5b/s1/tools/pr.sh <file> [options]`, at most 2 at once.
Check two of the "fails on its parent" proofs yourself. Report: numbered, file:line, severity (blocking / should fix / note), what you reproduced, what you did not look at. Never call the advisor.

Cerastes's modes (`--c++20 --clang_version=210108`) matter most: run your probes in them first. `$S/tools/edgyrun.py` runs a test file as EDG's harness does. The commits' copies on the upstream merge will be the ones assembled: a lambda path that the merge `81af5f444b` changed (`$S/merge-resolutions.md`) is in scope.
