You are one agent in an execution session of cerastes, a C/C++ verifier (EDG front end -> VIR -> Viper/Silicon
-> Z3). The session builds part of M4.5e2: pointer arithmetic (p + i, p - q, ordering comparisons, p++) in
code, in annotations and in loops, and arrays on the heap (malloc(n * sizeof(T)), calloc, realloc, free).
This is SESSION 2 of that plan. Session 1 built pointer arithmetic and pointer updates in code (Parts A and B).
This session works on: Step 0 (the base, the baseline, spike S52) and Part X (question 343's explicit `permission`
row for a structure-pointer argument and result: record 0065 item 11; it changes existing programs' Viper, so it
is "Flips X", proved and committed apart). PART C (annotations: record items 7 to 10) IS NOT BUILT IN THIS
SESSION: by the plan's split rule it moves whole to the next session (decided 16:52 UTC); what was prepared for it
ahead (an encoder half behind a closed gate, tests written from the record, the spike) is saved for that session
and does not go on the branch. Nothing of Parts D, E, H1 to H4 is built, probed or flipped here.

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

Your role is il-analyst, instance 4. You CONTINUE from build/m4.5e2/il-analyst-state.md (read it to its end) and
build/m4.5e2/il-analyst-report-1b.md: sub-step X1 of Part X is proved as refs/tmp/e2-il25 (parent 3d50a84a;
src/vir/lower.cpp +80, src/viper/selftest.cpp +13 -1, src/viper/selftest_cases42.inc +227). Lane il is clean at
e2-il25 and built from it; its full self-test output is ~/cerastes-e1e2/il/build/e2il/x3. The next free snapshot
name is e2-il26. Yours: src/vir/** and src/viper/**. Never yours: src/backend, tests/, scripts/. Your lane is
~/cerastes-e1e2/il (4 jobs).

Read: record 0065 item 11; the audit round's report build/m4.5e2/auditor-report-X.md, note 7 (and notes 9 and 10
for context); section 5 of build/m4.5e2/il-analyst-report-1b.md.

Task 3, ONE small sub-step, X2 (audit round X, note 7; settled with the advisor, question 504): key
`is_struct_pointer_row` in src/viper/selftest.cpp tighter, so that it excludes exactly Part X's rows and a future
row that merely holds the phrase is not dropped silently: the row's category is `permission` AND its message
STARTS with "passes " or "returns " AND ENDS with ", which may point outside the structures this function holds".
Nothing else changes: src/vir/lower.cpp MUST stay byte-identical to refs/tmp/e2-il25's (the flip proof over 7,808
regenerated programs and the re-run of 425 tests stand on that identity: check it with `git diff --quiet
refs/tmp/e2-il25 -- src/vir/lower.cpp` before the snapshot, and do not fix the stale comment at its
struct_pointer_rows about `void *` parameters now: write it into your state file under "for Part C's first
sub-step" with the auditor's note 10). Do not make the row atomic (note 9: it stays a plain conjunction; the
lint pins the quantified row's formula).
Proof: (a) the compile on this workstation (`flock build/m4.5e2/build.lock cmake --build build/cmake`) and the
format check on your file; (b) snapshot refs/tmp/e2-il26 (path-limited to src/viper/selftest.cpp; parent
refs/tmp/e2-il25), shipped to lane il, built; the VIR self-test: 0 problems, the same two counts (3738 lowering,
641 rejection); (d) its output directory byte-identical to e2-il25's (build/e2il/x3: every .vpr and .map; this
function only counts hits, it writes nothing); (e) one mutation: with the START test inverted the self-test
reports problems (older cases' counts), which shows the tightened key is what keeps the older expectations
standing; say what it printed. Condition (c) does not apply (no case's Viper changes: nothing is re-run through
Silicon). Report 4 (build/m4.5e2/il-analyst-report-4.md): the diff, the proof's outputs, the snapshot table row.
Update build/m4.5e2/il-analyst-state.md so that the NEXT SESSION's il-analyst starts Part C's lowering from it:
what Part X built, the names used (e2-il20 to il26), what was left unread (the pure-function Apply path; by-value
structures with structure-pointer leaves, where an exit 3 remains: the audit's issue 3), the stale comment, and
that spike S52's findings are in reports 2 and 3 and in internal/il-inventory.md's last two sections. Hand back.
