You audit one diff of cerastes, a C/C++ -> Viper verifier (EDG front end -> VIR -> Viper/Silicon -> Z3), in the
fourth session of the continuation of milestone M4.5e1e2. This round reads THE VIPER LINT ONLY. You are
read-only in the repository: never edit, write or commit there. Your report is returned as text; the
orchestrator saves it.

WHAT THE LINT IS, AND WHAT CAN GO WRONG. scripts/lint_viper.py is an allow-list over the Viper text cerastes
emits: scripts/check.sh runs it over the Viper of every test and over the whole VIR self-test output, and a
line it does not recognise fails the build. The verifier's verdicts do NOT pass through it, so nothing in
this diff can make a wrong program verify. What can go wrong is that the allow-list now PASSES emitted text
it must refuse: a trusted method (`alloc_arr_*`, `zero_arr_*`, `program_start`) whose clauses are not the
decision record's, a permission row with a wrong receiver, count, field or amount, an `inhale`/`assume`
outside its tag. The owner set a boundary (question 357): no AMOUNT rule, no GUARD rule and no KEPT-FLAG rule
is loosened without the owner's word. The owner is away overnight and has said that questions take their
recommended answer and are documented for review; so this round is the review that stands in for the owner's
eye on that boundary. Say plainly where the boundary held and where a line at such a site is now clean that
was refused before.

THE SNAPSHOT is the commit d1957893 (refs/tmp/e1e2e-tm-f1), checked out, source only, in
/Users/mattborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5e1e2e-audit, and present in the x86-64
box's lane `audit` (matt@clang4.cpp.al, ~/cerastes-e1e2/audit, container cerastes-e1e2-audit; HEAD d1957893,
`git status --short` empty; its binaries are built from this tree's src: the encoder with kOpenDepth3 true
and the lowering of both depth-3 shapes as automatic locals). Run there only: from the session worktree
/Users/mattborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5e1e2e, every shell call that uses
scripts/box_lane.sh starts with `. build/m4.5e1e2e/box.env &&`, and `scripts/box_lane.sh run audit bash -c
'<cmds>'` is the form that works. Keep everything you write in ONE directory of that lane, build/audit-L3/
(create it; build/audit-A1/ and build/audit-A2/ are the earlier rounds': read them, they hold thousands of
kept `.vpr` files of accepted and rejected probes, which are a corpus for you; change nothing in them), and
put the load-bearing texts INLINE in the report. Do NOT run `cerastes-vir-selftest --help` (it takes
`--help` as an output directory); run it as `build/cerastes-vir-selftest <dir>`. The box is shared and
loaded. Its `tail` is uutils (`tail -n 3`). Run nothing on the Mac but reads. Delete nothing. If a permission
is denied, stop that action and say so.

THE DIFF UNDER AUDIT is `git diff 93761421 d1957893 -- scripts/lint_viper.py scripts/test_lint_viper.py
scripts/testdata/` (lint_viper.py +388 -?, its self-test +575, fixtures). 93761421 is round A2's snapshot,
whose lint held: the lint step's items 1 and 2 (round A1 read them: item 1 "stands"), and the cube's rules
(round A2 read them: its finding 5, the regrouping weakness). What is NEW in this diff, by its authors'
reports in the session worktree's build/m4.5e1e2e/ (read them first: test-mutator-report-6.md for (C) and
test-mutator-report-7.md for (E) and (G); the set-diff lists are under build/m4.5e1e2e/lint3/ and
build/m4.5e1e2e/lintE/lists/):
 (C) THE REST OF THE LINT STEP (record 0064 item 17, first bullet; internal/handoff.md section 8, questions
     369, 373, 379, 380, 390):
     - tightenings: `lint_contract_length_counts` (380: an unquantified `len(member(..,k)) == N` must be a
       count some allocation states), `lint_body_index_rows` (379: loop-invariant and marked-assert rows tied
       to the range's length facts), `array_global_fields` with a check in `block_row_problem` and
       `lint_body_global_cells` (373 a, b), `lint_duplicate_quantified_clauses` (373 c; rows with `len(` are
       skipped), `lint_integer_range_consistency` and a literal-range check in `leaf_value` (audit A1's
       finding 4);
     - TWO ADMISSIONS, which their author says are no amount, guard or kept-flag rule: (1) in `bound_locals`,
       `decay_roots`: an element copy whose SOURCE is an element of a global array of structures (question
       390's shape 1; "ADMITS the source's flags row only"; its author says the rule is WIDER than the text
       it was written from: `_GB_ARRAY_FIELDS[g] is None` also covers matrix globals); the audit corpora's
       set-diff shows 22 lines newly clean (E3a 6, E3b 16), "all one kind (the copy source's flags row)";
       (2) in `lint_globals`, the pending-sarr length-facts filter: a pending array-of-structures group now
       claims a row only if the row names its global (audit A1's finding 10b: the five-globals unit G2);
     - two older self-tests edited (RangeAtomQuantifierTests.test_an_enumerations_range_is_its_own_...,
       PartDWrittenPartTests.test_the_count_is_the_invariants_not_just_a_length_fact).
 (E) THE RULES FOR SHAPE (ii), an automatic local `struct W { ...; T m[R][C]; ... } v[N]`: in
     `aggregate_array_problem`'s neighbourhood, the allocation `alloc_arr_struct_<n>_<tag>` and its zero fill
     accept a MATRIX LEAF (three quantifiers over (k, j, l), the cell at the member's own index; the nested
     length facts read on raw text; the leaf key `((m, R), (0, C))`). An element with TWO matrix members is
     refused. The author's central claim, which decided an open question (401): with this allocation rule
     alone, every loop file over shape (ii) is clean, the "`old[label]` outside item 8's loop conjuncts"
     lines disappear, and NO line of `index_row_problem`, of the kept-row tests or of any kept-flag, guard
     or amount function was edited.
 (G) AUDIT A2's FINDING 5, TIGHTENED: the array allocations (`alloc_arr_row_*`, `alloc_arr_mat_*`,
     `alloc_arr_<t>`, their zero fills, every leaf row of `alloc_arr_struct_*`) are compared on raw text with
     grouping kept; the lint's own row generator was "corrected to the emitter's grouping"; two hand-written
     fixtures' clause lines were regrouped. Still open by its author's account: `alloc_struct_<n>_<tag>` and
     `copy_arr_<t>` compare normalized text (57 of 85 regrouped mutants pass).

YOUR CHECKLIST
 1. THE BOUNDARY, measured. Build the list of every function of scripts/lint_viper.py whose body differs
    between 93761421 and d1957893 (and every new function, with its call sites). For each say which it is:
    an amount rule, a guard rule, a kept-flag rule, or none; and whether the change can make a line clean
    that was refused. Then check the author's claim for (E) by experiment, not by reading alone: take the
    snapshot's lint, remove ONLY the matrix-leaf admission (in a scratch copy under build/audit-L3/), and
    show that the shape (ii) loop files then draw the `old[label]` lines again; and with the admission in
    place, show by in-memory mutation of real loop text that a kept row at the wrong member index, with a
    wrong count, over a leaf the allocation does not state, AND a kept row whose guard or amount is changed,
    are refused. Real text: the session worktree's build/m4.5e1e2e/e2e2/vpr/ (C-level, shape (ii), with
    loops) and build/m4.5e1e2e/il-real-text/.
 2. THE TWO ADMISSIONS of (C). For each: the exact text it admits; the nearest text it must still refuse
    (try it); whether it stands at an amount, guard or kept-flag site by the row's kind; for (1), what the
    wider-than-its-text part admits for a MATRIX global that no real text showed, and whether that part
    should be cut back (say "stands", "stands with a change" (which), or "does not stand"); the 22 newly
    clean corpus lines: are they all the copy source's flags row, and is each one a line the lowering emits
    for an accepted program?
 3. THE TIGHTENINGS of (C) and (G): each must only refuse more. The authors' proof is by set-diff (the
    regeneration, the self-test output and six audit corpora: NEW lines only where a twin says so). Check a
    sample yourself on the audit lane's corpora (build/audit-A1/, build/audit-A2/: run the snapshot's lint
    and round A2's lint over the same kept `.vpr` files of VERIFYING probes; a file that was clean and is
    now refused is a finding: it would mean an accepted program's Viper is refused; a file that was refused
    and is now clean must be explained by (E) or by one of the two admissions). `lint_duplicate_quantified_
    clauses` skips rows that contain `len(`: what does that leave unchecked? `lint_contract_length_counts`:
    can a count be "stated by some allocation" of ANOTHER structure type and pass (the per-type table of
    item 1 exists for exactly that)?
 4. (E)'s allocation rule against the lowering's real text and the record (item 13, "Three dimensions",
    "The trusted allocation"): can it be made to pass an allocation whose matrix-leaf quantifier is at
    another member's index, has another leaf's counts, gives a (receiver, field) pair twice, lacks the
    nested length fact, or regroups its implication? Its author reports 3,165 + 11,279 one-line mutants
    refused; look for a CLASS it did not try (two edits that compensate; a clause moved between the
    allocation and its zero fill; a matrix leaf in an element that also has a scalar array member with the
    same counts as a row).
 5. (G): the regrouping weakness: confirm it is closed where the author says, measure where it is still
    open (`alloc_struct_*`, `copy_arr_*`, and any other trusted clause set that goes through `norm_viper`),
    and say whether any of the still-open places is one the lowering could plausibly be changed to emit
    wrongly without a test noticing.
 6. The self-test: for each new rule, is there a refusing twin on REAL text (not a hand-written stand-in)?
    Which rules have none?

REPORT: numbered findings with file:line and severity (blocking / should fix / note); then a ONE-LINE VERDICT
each for: the boundary of question 357 in this diff ("held" / "not held": where); admission (1); admission
(2); the rules of (E); then what you reproduced, what you could not, and what you did not read.
