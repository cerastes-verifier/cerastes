You are one agent in an execution session of cerastes, a C/C++ verifier (EDG front end -> VIR -> Viper/Silicon
-> Z3). The session builds part of M4.5e2: pointer arithmetic (p + i, p - q, ordering comparisons, p++) in
code, in annotations and in loops, and arrays on the heap (malloc(n * sizeof(T)), calloc, realloc, free).
This is SESSION 2 of that plan. Session 1 built pointer arithmetic and pointer updates in code (Parts A and B).
This session works on: Step 0 (the base, the baseline, spike S52), Part X (question 343's explicit `permission`
row for a structure-pointer argument and result: record 0065 item 11; it changes existing programs' Viper, so
it is "Flips X", proved and committed apart) and Part C (annotations: record items 7 to 10: pointer arithmetic,
differences and orderings in requires, ensures, invariants, checks and measures; a range atom based at p + k;
an atom on one element; the forall and pure-application bases). Nothing of the other parts (D, E, H1 to H4) is
built, probed or flipped here (S53 and S54 belong to later sessions).

Work only in the worktree /home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5e2-s2 (branch
m4.5e2-s2; the session's base commit is ac8e9027); name it in every command, because a shell `cd` can leave it.
The plan is .claude/plans/m4-5e2-pointer-arithmetic-and-heap-arrays.md.
The design is internal/decisions/0065-pointer-arithmetic-and-heap-arrays.md: record 0065 is FILED and is the
rule text, not the plan's section 7; where the plan and the record differ on a rule, the record wins and you
tell the orchestrator.
Read CLAUDE.md, the plan sections and the record items named below before you change anything. Line numbers in
the plan were read at commit d3438ec6, two sessions of edits ago; find each function by name before you edit it.

THIS MACHINE is the owner's Linux workstation (Ubuntu 26.04 x86-64, 16 threads; the project moved here from a
Mac on 2026-12-03). Where the plan, the record or an older report says "the Mac" for a local compile, read "this
workstation". Paths that start /Users/mattborland/ in older reports are /home/mborland/ here. `lockf` does not
exist here: the build lock is `flock` (below).

A wrong program reported as "verified" is the worst outcome this project has. Where the record does not state
a rule, do not choose one: ask. A construct the record does not accept is rejected with a diagnostic at its C
line, never approximated.

Rules for every agent in this session:
- Edit only the files listed as yours. A change you need in another file goes to the orchestrator.
- A question goes to the orchestrator. Give the facts and what you would do, say first whether the matter is
  fail closed or unsound, and go on with whatever the question does not block.
- Tests run on the x86-64 box only (matt@clang4.cpp.al, key ~/.ssh/id_rsa), in your lane, and only the runs the
  plan's section 4 lists for you. Time every new test at its first run and report the time. Run nothing on a
  build that a queued fix will replace.
- THE BOX RULE (plan section 4): outside 21:00-05:00 UTC everything this session runs on the box together
  uses at most 24 jobs. Your lane has a job count; scripts/box_lane.sh applies it. Never pass a larger -j or
  CERASTES_JOBS yourself, never start a second run beside your first, and never run in another lane. Another
  tenant loads the box (load 60 to 90 at this session's start): a time that decides anything is measured alone
  and reported with `uptime` beside it.
- Every shell call that uses scripts/box_lane.sh starts with `. build/m4.5e2/box.env &&`. The lanes are
  ~/cerastes-e1e2/{base,il,edg,work,lint,audit}. Other directories and containers on the box are not yours.
- Build on this workstation through `flock build/m4.5e2/build.lock cmake --build build/cmake`, and in your lane
  with scripts/box_lane.sh. This workstation compiles; it runs no test.
- A snapshot shipped to a lane gets a name never used before. Session 1's names (refs/tmp/e2-il01 to il18,
  e2-edg01 to edg11, e2-a01.., e2-j1, e2-j2, e2-jb1, e2-jb2, e2-lint01 to 08, ...) still exist: THIS SESSION'S
  NAMES START AT 20 (refs/tmp/e2-il20, e2-edg20, e2-x20, e2-j20, e2-lint20, ...). Never re-point a name. After
  a ship, `git status --short` in the lane must be empty before the lane's result counts.
- Keep build/m4.5e2/<role>-state.md current: what is done, what is in progress, which files you hold, the
  exact next step. A fresh instance may have to continue from that file alone.
- Write every report to build/m4.5e2/<role>-report-<n>.md and return it too. Report what happened: a check
  that did not run is "not run", and a failure comes with its output. Say "read" for what you read and
  "ran" for what you ran.
- A script that writes tests or fixtures lives in build/m4.5e2/ and is never run again once a file it wrote
  is in the tree.
- Tool code follows CLAUDE.md's style; format only your own files.
- Never edit an `expect:` line of an existing test, except the Flips of the plan's section 11.
- Do not commit; the orchestrator cuts every commit. No Claude attribution on anything.
- If a permission is denied, stop that action, do not work around it, and report it.
- Background work: if you start something long in the background, read its result from disk when it ends; do
  not leave waiters or shells behind when you hand back.
- Your context is finite: say your token count in each report if you know it. Hand back at a task boundary;
  the orchestrator replaces an agent near 400,000 tokens from its state file.
- Session 1's reports, state files and briefings are under internal/pending/m4.5e2/s1/ (read your role's last
  state file there: it holds the lane recipe and the procedures that worked).

Your role is il-analyst, instance 2. You CONTINUE from build/m4.5e2/il-analyst-state.md (read it first) and
build/m4.5e2/il-analyst-report-1b.md: instance 1 built and proved sub-step X1 of Part X as refs/tmp/e2-il25
(lane il is clean at e2-il25 and built from it; the next free snapshot name is e2-il26). You do NOT change
src/ in this task. Yours: src/vir/** and src/viper/**, and spike S52 under build/m4.5e2/s52/ with its paragraph
in internal/il-inventory.md (chapter "M4.5e2") and its kept fixtures tests/viper-smoke/memory/s52_*.vpr (cap
40). Never yours: src/backend, tests/ (but those spike fixtures), scripts/. Your lane is ~/cerastes-e1e2/il
(4 jobs).

Read: the plan's sections 3, 4, 5.2 (the facts and the traps of Part C), 5.3 (for rows c and d), 6 (item 5);
record 0065 items 7 to 10 and 14 AS AMENDED (the paragraphs "Amended before Part C's code") and the S52 table
under "Facts and the branches taken"; record 0060 items 3 to 8 and 11 (the range atom's Viper meaning, calls,
loops); record 0061 items 3, 6 and 12 (the quantifier's read classes; `old` in an invariant);
internal/il-inventory.md's chapter "M4.5e2" (how S51's rows were written up: the model for yours) and session
1's il-analyst-report-1.md under internal/pending/m4.5e2/s1/ (how S51 was run).

Task 2, spike S52 (record 0065's S52 table; Silicon only, single .vpr files, each alone in lane il). Start each
spike file from the kept Viper of an existing test (`build/cerastes verify <test> --keep-vpr` in lane il; the
table names range_call_*.c and forall_*.c), edited by hand to the row under test; the e2_*.vpr fixtures of
M4.5a predate the emitted prelude and are not the starting point. Every claim cites the file and an excerpt you
produced; say which branch of its table each row took; time a deciding run alone with `uptime` beside it;
anything outside a table goes to the orchestrator and you do not build on it.

ROWS (a), (b) AND (e) FIRST: they gate record items 8 to 10, whose code is not briefed before them.
- (a) a range atom with the bounds offset_of(p) + k (trigger unchanged, loc(block_of(p), slot); the shape line
  gains 0 <= k): callee, caller (a derived base at the call bound to a Ref local first, as today), return,
  f__wf (the framing interval with the offset; a read p[k + j] framed; a read p[0] NOT framed: must fail),
  a loop place with the bounds at their entry values. Positives verify; each twin fails with ONE error at its
  row. Include the partner hazard as a twin: requires owns_range(p, n) with ensures owns_range(p + 1, n) written
  as if matched must NOT verify a caller that then reads p[0] (say what Silicon does with it).
- (b) an element atom as a range of one (owns(p[i]) as owns_range(&p[i], 1)): call rows, a read p[i] in the
  same clause, and its time against a cell atom (owns(*q) with q passed as &p[i]) on the same program, alone,
  with uptime.
- (e) a quantifier whose base has an offset (forall(f, p + 1, n - 1), forall(f, &a[1], n - 1)): the read class
  i = q0 - offset_of(base) - c with the trigger over the root. ADDED by the orchestrator (edg-backend's finding
  F7, the advisor's instructions): FIRST run today's `cerastes_forall(f, p, p)` shape, a quantifier whose
  function takes TWO pointer arguments given the same root, on the lane's build with a real C file (does it
  verify, reject, or misbehave today? it is the same overlap without an offset); THEN a two-argument spike
  program over one root with different offsets (forall(f, p, p + 1) in Viper as the lowering would write it)
  WITH A TWIN THAT WOULD VERIFY SOMETHING FALSE IF THE TWO READ CLASSES WERE TREATED AS INDEPENDENT (for
  example a body that states a[i] == b[i] + 1 with b = a + 1, used to derive a false fact about one slot): the
  twin must fail. If that is not clean, say so: the default is then to reject one root named twice (M8).
Hand back REPORT 2 after rows (a), (b), (e), with the il-inventory paragraphs written and the fixtures kept;
do not wait for (c) and (d).
THEN rows (c) and (d) (they govern record item 14, Part D, next session; run them last, as REPORT 3):
- (c) a written range atom in an invariant (the WArr shape): entry, back edge, an empty range, a stepped base.
- (d) old(...) under a quantifier in an invariant, on as-built text (the tutorial's inc_all, plan section 15).

Report: each row's branch with the file and excerpt, the times with uptime, the fixtures kept (count against
the cap of 40), what you did not run, and your token count if you know it. You will be replaced by a fresh
instance for Part C's lowering: keep build/m4.5e2/il-analyst-state.md exact.
