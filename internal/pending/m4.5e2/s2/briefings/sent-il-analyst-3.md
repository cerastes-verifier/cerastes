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

Your role is il-analyst, instance 3. You CONTINUE from build/m4.5e2/il-analyst-state.md (read it first, to its end:
the last section is instance 2's, with how to run on the box and where its generators are) and
build/m4.5e2/il-analyst-report-2.md (spike S52's rows (a), (b) and (e): done, each on its expected branch; 30
fixtures tests/viper-smoke/memory/s52_{a,b,e}_*.vpr; the write-up is the last section of
internal/il-inventory.md, "S52 rows (a), (b) and (e)"). You do NOT change src/ in this task; lane il is clean at
refs/tmp/e2-il25, built from it, and stays on it (the next free snapshot name is e2-il26; you need none).
Yours: src/vir/** and src/viper/**, spike S52 under build/m4.5e2/s52/ with its paragraph in
internal/il-inventory.md (chapter "M4.5e2") and its kept fixtures tests/viper-smoke/memory/s52_*.vpr (cap 40).
Never yours: src/backend, tests/ (but those spike fixtures), scripts/. Your lane is ~/cerastes-e1e2/il (4 jobs).

Read: the plan's sections 3, 4, 5.3 (loops: the facts and the traps of Part D), 6 (item 5) and the in-place loop
`inc_all` in section 15; record 0065 item 14 and rows (c) and (d) of the S52 table under "Facts and the branches
taken", and items 8, 9, 12 and 13 for context; record 0061 item 12 (`cerastes_old` in a loop invariant: the
design) and items 3 and 6; record 0060 items 4 and 11 (the range atom's Viper meaning; loops); record 0038
(written atoms in invariants) where item 14 leans on it; in src/vir/lower.cpp, read-only, how a written atom
(WAtom) and the array part of a written owns (WArr) are emitted today, so that your Viper is what the lowering
would write.

Task 2b, spike S52 rows (c) and (d) (they govern record item 14, which Part D builds NEXT session; nothing is
built from them in this session). Silicon only, single .vpr files, each alone in lane il through
`scripts/run_tests.py -v`. Start from the emitted Viper of small real C programs (`build/cerastes verify <file>
--keep-vpr` in lane il), as instance 2 did; every claim cites the file and an excerpt you produced; say which
branch of its table each row took; time a deciding run alone with `uptime` beside it; anything outside a table
goes to the orchestrator and you do not build on it.
- (c) a written range atom in a loop invariant (owns_range(q, m) / reads_range(q, m) in a CERASTES_INVARIANT, q a
  pointer local, a parameter's copy or a base at an offset): the WArr shape (the conjuncts of a range place under
  the atom's guard; the amount taken from the first slot at loop entry; an empty range holding the liveness
  fraction only). Run: entry, back edge, an empty range, a stepped base (the base moves each iteration and the
  count shrinks: owns_range(q, end - q) or (q, n - i) with q == p + i). Expected: verifies; twins fail at MARKED
  rows, never at Silicon's own invariant check (a failure at Silicon's own check is the "otherwise" branch: say
  so with the output). Include the vacuity run (an `assert false` after the loop and inside the body must be
  reported).
- (d) `old(...)` under a quantifier in an invariant, on as-built text: the tutorial's `inc_all` (plan section
  15): Viper's unlabeled `old(...)` in the invariant as the method's entry state, the OLDFRAME obligation line,
  the two invariants with `added_one` and `unchanged_from`. Expected: verifies; the off-by-one twin (i + 1 for i
  in the first invariant's forall) fails at `invariant-entry`. The emitted text for the quantified invariant
  WITHOUT old exists today (verify the same program with a function that does not use cerastes_old to get it).
ALSO, small, first: two fixtures instance 2 left in the tree model an UNSOUND encoding and expect `verified`
(tests/viper-smoke/memory/s52_e_two_classes_drop2_mutant.vpr and s52_e_two_classes_indep_mutant.vpr). Move both
out of the tree to build/m4.5e2/s52/mutants/ (plain `mv`; they are untracked) and make the il-inventory section
name them by that path: the smoke suite holds no must-verify fixture of an encoding the lowering must never
write. That leaves 28 fixtures, so 12 for rows (c) and (d).
REPORT 3 (build/m4.5e2/il-analyst-report-3.md): each row's branch with the file and excerpt, the times with
uptime, the fixtures kept (count against the cap of 40), the il-inventory paragraphs written, what you did not
run, and your token count if you know it. Hand back with it. Keep build/m4.5e2/il-analyst-state.md exact: a
fresh instance takes Part C's lowering after you.
