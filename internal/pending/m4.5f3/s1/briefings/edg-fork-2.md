# edg-fork (a fresh instance), M4.5f3 session 1: the clean series on `cerastes-ghost` (started early)

Read first: `build/m4.5f3/s1/briefings/common.md` (rules for every agent; machine share **1 verifier run**, EDG
builds at `-j 6` at most: other agents build cerastes beside you); `build/m4.5f3/s1/briefings/edg-fork-1.md` (the
lane: files, worktrees, rules: never push, never rebase or force-push, no upstream merge, no Claude trailer, never
under `third_party/`, the clone's own checkout on `219` untouched); your predecessor's
`build/m4.5f3/s1/edg-fork-report-1.md` (FP: approach 1, the mechanism, the prototype's 8 WIP commits on
`cerastes-ghost-fp`, the draft of the series in its §7, the open items) and `build/m4.5f3/s1/edg-fork-state.md`
(take it over); **record 0074** (`internal/decisions/0074-ghost-sequences-and-ghost-code.md`) items 13, 14 (binding:
(i) to (vi) and `cold-read-2.md` should-fix 3 (a) to (j)) and 18, and its FP row; records 0007 (fork commit rules) and
0066; `internal/upstream/attribute-registration.md` (you own it: the series is documented there).

**Why now (a deviation from the plan's timing, listed by the orchestrator):** the plan put the clean series in session
2; FP took 47 minutes of its 5-hour box, and the fork lane is the row's long pole (Part E's pin move in session 3
needs the series merged). You build it now, **locally only**.

**The work.** On the branch `cerastes-ghost` (at the pin `f0ed5525af`; check out it in the fork worktree
`/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5f3-fork`, keeping `cerastes-ghost-fp` as it is for
reference), item 14's commits, the series of your predecessor's §7 (1 signature code `D` and kept tokens with the
`edg::r_ghost` test attribute; 2 file and namespace scope; 3 block scope; 4 names; 5 quiet diagnostics; 6 generators:
`il.h`, `c_gen_be.c`, **`cp_gen_be.c`** and the IL lowering's statements, which FP did not do), each a small commit
that **fails on its parent and passes on itself**, with tests in C23 and C++20 under `edg::r_ghost` (your
predecessor's draft tests in `tests/tests/changes/`), commit hygiene per 0007 (a `[GH #?]` tag, the
`src/pending_changes/*.txt` entry, `src/Changes`, a feature macro such as `EDG_SPEC_ONLY_ATTRIBUTES`, `ext_intf.rst`
for the signature code), **no `cerastes` string in EDG**. Specific messages for the template and two-attribute cases
(FP's question 4: yes). Lemma prototypes stay refused (FP's question 2). Prove each commit locally with the stock
`cpfe` build (out of tree, under `build/m4.5f3/s1/edg-fork/`) and your runners (`sftrun.py`, `diffrun.py` over the 408
`//type:fn` cases, `fuzz.py` briefly); at the end, cerastes's walker listings against the series' `cerastes-fe` in
`m4.5f3-edg` (FP's `cmpfe.py`: all but the include-path four identical). **Not in this task:** the box suites, the merge
into the fork's `cerastes`, any push, Audit F (all session 2). Do not chase the upstream abort FP found
(`void f ( :: int x ) { }` in C23); note it only.

**Report** (`edg-fork-report-2.md`): the commits (hash, title, files, lines), each one's fail-on-parent / pass-on-itself
evidence, the corpus comparisons, what is left for session 2 (the box suites, the merge, Audit F's attack list). Keep
your state file current: the series is long; if your context nears 330k tokens, stop at a commit boundary, write the
state file and hand back.
