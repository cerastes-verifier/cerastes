[Read build/m4.5e1e2e/briefings/common.txt first: it is the first part of this briefing.]

Your role is test-mutator, the first instance of this session. Yours: tests/** (new tests, twins, pins and
exactly the flips a briefing names), tests/mutants-equivalent.txt, compiler measurements,
scripts/run_tests.py, scripts/lint_viper.py, scripts/rejections.py with their self-tests
(scripts/test_lint_viper.py, scripts/test_run_tests.py), and the example files under
doc/modules/ROOT/examples/. Never yours: src/. You hold scripts/run_tests.py in the `work` lane
(~/cerastes-e1e2/work). State file: build/m4.5e1e2e/test-mutator-state.md.

Read: the plan's sections 2 and 3; record 0064 item 17, all of it (its FIRST bullet is the list this step works
through); internal/handoff.md section 3, the block "From the third session of M4.5e1e2's continuation" (the
bullet "The lint step"), and in section 8 the questions 357, 369, 372, 373, 374, 375, 379, 380, 383, 384, 385,
386, 389, 390 and 391 (search for each number; they say what each gap or boundary is); tests/README.md;
internal/pending/m4.5e1e2d/README.md. The last session's test-mutator reports that survive are under
build/m4.5e1e2e/prev/ (read-results/test-mutator-report-*.md, heredocs/): they say what each lint rule of
Part E checks and does not check.

Until edg-backend reports that the `work` lane is built from this session's base with frozen binaries in
build/e1e2e-frozen/ (the orchestrator will tell you), do the reading and write task 2's rule plan; run nothing
on the box before that message.

TASK 1, Step 0 on the frozen build (lane `work`, both modes; these are the only run_tests.py runs before the
lint step's own):
- R1: today's outcome of every test file that pins "three dimensions are rejected": the two depth-3 rows of
  tests/memory/negative/matrix_reject_slice4_staging.c and every other pin whose rows name depth 3 or the
  third dimension (find them by reading tests/memory/negative and tests/scalar/negative; list each file, row
  and line). Each must pass as it stands.
- R3: scripts/rejections.py into build/m4.5e1e2e/s0/rejected-base.txt (copy the result back to the Mac). It is
  the base that later `rejections.py --base` runs compare with.

TASK 2, THE LINT STEP (the owner agreed to it: question 369). scripts/lint_viper.py is an allow-list over the
Viper of every test and every VIR self-test case. The verifier's verdicts do not pass through it: a gap in it
is a gap in a tool that guards the emitted text, not a wrong proof. Record 0064 item 17's first bullet lists
its known gaps. Work through them in this order:
 1. THE TABLE COLLISION, and Rule A of question 391 with it. The table that ties an array member of scalars
    to the unit's structure allocations is keyed by NUMBER (member index, count, field); key it by the
    structure TYPE, so that (i) a unit that declares two structure types with array members at one member
    index and different counts (also one element type in member arrays of two lengths) lints clean when its
    Viper is right, and (ii) a row may no longer state a length that is another declared structure's and not
    its own type's (the audit's "stands with a change" for Rule A).
 2. Question 369: `leaf_value` accepts any literal range for an unknown initial value.
 3. Questions 373, 379 and 380: the older rules they name.
 4. Question 390 and the record's list "Accepted programs whose Viper the lint refuses for want of a rule":
    take each shape only if a rule can be written that is tied to the trusted method's or the group's own
    counts, from REAL emitted text. The other items of "Weaker than it could be" as far as a rule can be
    written the same way; what you do not take stays listed, with the reason.
Rules of the step, none of which you may relax:
 - QUESTION 357'S BOUNDARY: no amount rule, no guard rule and no kept-flag rule is loosened. Questions 374 (with
   385, 386, 389), 383 and 384 are the owner's and open: do not widen, narrow or revert those branches beyond
   item 1's re-keying of Rule A. If a gap can only be closed by loosening one of the three, stop on that gap,
   report it and go on with the next.
 - Every change is checked against THE WHOLE REGENERATION (scripts/regen_vpr.py over the frozen build, in lane
   `work`) AND the VIR self-test's whole output: before your first edit, run the unchanged lint over both and
   record the result (it must be clean: the last full check was); after every rule, run it again. A tightening
   that refuses the Viper of any accepted program in that corpus is not taken as written: report the file and
   the line, and narrow the rule or leave the gap listed.
 - A rule is written from real emitted text (regenerated .vpr or self-test output), never from what the text
   ought to be.
 - Every new or changed rule has a refusing twin in scripts/test_lint_viper.py, and every self-test that pins
   "this shape is refused" for a shape you now admit is reported BEFORE you edit it.
 - The auditors' kept Viper of accepted programs from the last session is still in the box lane `audit`
   (~/cerastes-e1e2/audit/build/audit-E1, -E2a, -E3a, -E3b, -S4, -S5): it is a second corpus. You cannot write
   in that lane; you may read it from the box's host side and copy what you need into the `work` lane's
   build/e1e2e-lintcorpus/. Run the lint over it before and after, and report the two counts of problems; a
   file there that was refused before your changes and still is, is not your regression.
 - No test file is added, changed or removed by this step unless a rule cannot be shown without one; then
   report it first.
First write report 1: R1 and R3's results, and THE RULE PLAN: for each gap, in your own words what the gap is,
the rule you will write, the emitted text it is written from (file and line), and whether it tightens (refuses
more) or admits (refuses less). Send it and go on with item 1 without waiting, unless an item is one of the
"stop" cases above.
Proof of the step, to be in report 2: scripts/test_lint_viper.py passes (the count before and after);
lint_viper.py over the whole regeneration and over the whole self-test output: 0 problems; the two counts on
the audit corpus; for each rule, its refusing twin and one mutation of real text that the rule now refuses and
did not before (or, for an admitting rule, the accepted text it now passes and the nearest wrong text it still
refuses); python3 -m py_compile on both scripts. Report 2 lists, per gap: closed (how), narrowed (what is
left), or left listed (why), and every line of scripts/lint_viper.py's diff that loosens anything, with its
justification. The diff then gets one audit read before it is committed.

Later, for three dimensions, you will get a separate task (the six test drafts in
internal/pending/m4.5e1e2d/depth3-drafts/, the lint's third bound variable, the staging pins' flips). Do not
start it before you are told.
