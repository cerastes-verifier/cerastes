# Audit M1: the four earlier merges of the EDG fork, read as merges for the first time (time box: 90 minutes)

You are the soundness-auditor. Read `/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m5b/build/m5b/s1/briefings/common.md` for the paths (`S`, `W`,
`C`); you write nothing in any repository. Write your report to `/tmp/claude-1000/s/398352668150/scratchpad/audit-m1/report.md` (your only writable
directory) and hand back its path, the verdict and the list of blocking items.

**What is audited.** The fork's branch `cerastes` (`c7c4769bca`) holds four merges that nobody has read as merges: `6cd339c21f` (upstream's 150 commits
of 2026-12-06 into the fork's rules; five conflicts), `53fc340af0` and `f60b5cabed` (the ghost series: spec-only code), `c7c4769bca` (the typedef
series). cerastes's next pin move adopts all four. Each: `git -C $C show --remerge-diff <merge>` for the resolutions, and
`git -C $C diff <merge>^1 <merge>` / `<merge>^2` where a side's change must be read beside the other's.

**The question.** A merge without a textual conflict can still disarm a rule: is every fork rule still reached on every path the other side changed? The rules
(their descriptions: `$W/internal/upstream/attribute-registration.md` §5; read the subsections you need):
1. the constant evaluation refusal (`RAF_NO_CONSTANT_EVALUATION`, §5.14), after upstream's `8433d662c4` reordered `process_ctor_work` in `interpret.c`: every way
   the interpreter can call or skip a function (constructors, conversion functions, destructors, virtual dispatch, trivial calls, defaulted functions, expansion
   statements, new builtins);
2. the spec-only name check (§5.15): a spec-only entity named in ordinary code is an error, on every path that upstream's 150 commits added (new
   statement kinds, expansion statements, `auto` casts, new expression scanners, new lookup routes);
3. the entity attachment and the must-match check (§5.6, §5.7, §5.9 to §5.11) on every declaration path;
4. the substitution error (§5.12): an error in a registered attribute's argument after substitution is always the error, never silent. (Known: three test cases print one
   error more since `e88c89dc43`, and an uncalled lambda with a `decltype(p)` parameter is silent; both are being fixed in this session, lane R: do not spend time on them.)
5. the erasure of spec-only entities from the code generators (`c_gen_be.c`, `cp_gen_be.c`, `lower_il.c`): new generator paths of upstream that would emit one.
What matters: could cerastes, built on this front end, verify a program that is wrong, because a refusal no longer fires or a contract changed meaning silently? A finding of
that kind is **blocking** (say which program). A lost diagnostic that only over-rejects or an internal error is a should-fix or a note.
You may run probes: a stock build of the merged tree at `c7c4769bca` will appear at `$S/r/stock/bin/cpfe` or `$S/q/stock/bin/cpfe` within about half an hour (the lanes' builds; they
change when the lanes edit: note the time, and copy the binary into your scratch directory first). Run probes with `CPFE_DIR=<dir> EDG_TREE=<worktree> $S/tools/pr.sh <file> [options]`;
at most 2 processes at once.
Report: a numbered list with file:line and severity (blocking / should fix / note), which claims you reproduced and which you could not, and for each of the five rules the paths you
checked, so that a reader sees what was not looked at. Never call the advisor.
