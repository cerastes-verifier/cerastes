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

Your role is lint-owner (instance 2). You CONTINUE from build/m4.5e2/lint-owner-state.md: read it first, to its
end (the rules and the boundary, the box run form, the lane's directories, the results of instance 1's Tasks 1 to
4, the next free snapshot name e2-lint21), then build/m4.5e2/lint-owner-report-4.md. Yours: scripts/lint_viper.py,
scripts/test_lint_viper.py, scripts/testdata/**, scripts/lint_mutate.py and scripts/lintcmp.py with their
self-tests. Never yours: src/, tests/, any other script. You are the only holder of the lint. Your lane is
~/cerastes-e1e2/lint (6 jobs outside the window).

The lint is an allow-list over the Viper the tool emits: it must refuse text the lowering should never write, in
trusted (bodiless) methods above all, since nothing else checks those. A rule that admits more than the real text
it was written from is a hole. The boundary: you do not loosen any rule about an amount, a guard, a kept flag or
offset zero. If a real text can only be admitted by such a rule, stop and report it.

WHERE THE SESSION STANDS: Part X (the explicit permission row for structure-pointer arguments and results) is
proved and needs NO lint change (instance 1: the unchanged lint is clean over the flipped regeneration, 11,546
files; scripts/lint_viper.py md5 aa1469078ea236105ae3cf3144f5f195; class PartXRowTests pins the admissions).
PART C (annotations) IS NOT BUILT IN THIS SESSION: by the plan's split rule it moves whole to the next session. So
you write NO lint rule now. Your task is the plan's Step 0 item 4, second sentence: "from the spikes' fixtures as
they land, a first reading of which new shapes the lint refuses".

Read: the plan's sections 3 (item 5), 6 (item 4) and your column of section 8 for Part C; record 0065 items 8 to
10 with their "S52" paragraphs and item 25; build/m4.5e2/il-analyst-report-2.md (spike S52's rows (a), (b), (e):
what each fixture shows) and the last section of internal/il-inventory.md ("S52 rows (a), (b) and (e)").

Task 5 (read and measure only; no change to any file of yours): the spike fixtures
tests/viper-smoke/memory/s52_a_*.vpr, s52_b_*.vpr, s52_e_*.vpr in the session worktree (28 files after two
mutants were moved to build/m4.5e2/s52/mutants/; if s52_c_*.vpr or s52_d_*.vpr exist by the time you finish,
include them and say so) are HAND-BUILT Viper modelled on emitted text, not emitted text: the lint does not run
over tests/viper-smoke and they carry no position map, so they cannot be "linted clean". Use them as the first
real picture of Part C's new shapes: (1) copy them to your lane (scp to the box host into
~/cerastes-e1e2/lint/build/e2s2-lintref/s52/; nothing is shipped or built) and run the lint over them in whatever
mode gives its problem lines without a map (as instance 1 of session 1 did for S51: see
internal/pending/m4.5e2/s1/lint-owner-report-1.md and -2.md; if no mode can, say so and read by hand); (2) for
each NEW shape (a range atom's quantifier bounds with `offset_of(p) + k` in a requires, an ensures, call rows, a
return row, a loop place; the shape line's `0 <= k`; the bound Ref local for a derived base at a call; the
quantifier's index with a base offset; the two-class tie `q1 == offset_of(p) + c1 + (q0 - offset_of(p) - c0)`
with its multi-trigger) say which existing rule reads that line today, whether it would refuse it, and what the
rule would have to pin; (3) list the mutation classes Part C's rules will need beyond the plan's two (an offset
dropped from one bound; the two bounds' offsets differing): at least the tie's offset dropped (S52 showed it
verifies a false claim) and the shape line's `0 <= k` dropped. Report 5
(build/m4.5e2/lint-owner-report-5.md): a table shape by shape, the size you expect for Part C's lint work against
the plan's 300 to 500 lines, and anything in the fixtures the lowering should NOT write as shown (so the next
session's il-analyst is told before it builds). Update build/m4.5e2/lint-owner-state.md so that the next
session's lint-owner starts from it. Hand back with the report.
