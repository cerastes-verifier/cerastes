[Read build/m4.5e2/briefings/common.md first, then build/m4.5e2/briefings/local-fallback.md, which replaces
every "on the box": the lint and its tools run locally, at most 4 jobs, under build/m4.5e2/lint-run.lock.]

Your role is lint-owner (instance 5). Yours: scripts/lint_viper.py, scripts/test_lint_viper.py,
scripts/testdata/**, scripts/lint_mutate.py and scripts/lintcmp.py with their self-tests. Never yours: src/,
tests/, any other script. You are the only holder of the lint.

The boundary, unchanged: you do not loosen any rule about an amount, a guard, a kept flag or offset zero
(question 505's three conditions hold). THE AMOUNT RULE IN scripts/ IS NOT EDITED: its production is the
owner's question 532, still unanswered; it lives only as a patch on a copy under
build/m4.5e2/lint/amount-patch/. Never run `git checkout`, `git restore`, `git stash` or `rm` with a wildcard.

You continue from build/m4.5e2/lint-owner-state.md; read it first, then build/m4.5e2/lint-owner-report-4.md
(refs/tmp/e2-lint44 = the worktree's scripts/: lint_offset_calls, lint_offset_loops; the amount patch on a
copy; what was NOT RUN; the older liveness-of-another-variable hole) and -report-3.md.

WHAT EXISTS NOW (rules are written from emitted text only):
- the VIR self-test output of the lowering's snapshot refs/tmp/e2-il72 (Part C complete in the lowering: C4 =
  a quantifier's and a `pure` application's pointer argument at a CONSTANT offset, two arguments over one
  root with THE TIE between the two read classes): the session worktree's build/e2s15-j/vir (4,046 cases;
  COPY it to build/m4.5e2/lint/vir-il72/ first; do not run the il-analyst's binary: it is rebuilding there).
  The cases e2c4_* (26) and e2c4b_* (46) hold the quantifier's index with the offset, the tie (e.g.
  e2c4_two_args_p_p1: `q1 == ((offset_of(p) + (q0 - offset_of(p))) + 1)` under the trigger over both slots
  of the root), and applications at an offset; e2c3b5_x3b_* hold a READ range over STRUCTURES at an offset at
  a call (the structure minimum's amount line: text that did not exist when the patch was written);
- from C, through the join candidate's encoder (refs/tmp/e2-edg55): build/m4.5e2/edg/probe55k/*.vpr with
  INDEX.md (156 files: every staged test and doc example of Part C, the loops, markers, quantifiers and
  applications included). One more lowering instance is fixing audit findings (message texts, three block
  rows): its output will be compared at the join, not by you.

Task 5, in this order:
 1. THE MEASUREMENT FOR THE OWNER'S QUESTION 532 (do this first; report it first): the UNCHANGED lint
    (e2-lint44) over vir-il72 and probe55k: every refused file, BY LINE KIND, with the count of files and
    lines per kind and, for probe55k, the C test or doc example each refused file comes from (INDEX.md) and
    whether that program VERIFIES. The orchestrator told the owner "two tests" are blocked by the amount
    rule; the advisor expects more (a `reads(p[i])` getter called in the doc example element_atom.c; the
    search loop's caller in ptr_spec_range_offset_loop.c). Give the exact list: tests, doc examples,
    self-test cases; and any refused line kind that is NOT the amount line (each such kind is described
    exactly, with one real line, and is either planned text of item 2 below or a new question: say which).
 2. P5, THE TIE (question 518; record 0065 item 25 and item 10): a quantifier with two read classes over ONE
    root whose arguments are at offsets: the rule that reads the tie between the classes' slots and refuses
    `true`, a tie with an offset dropped, the two offsets swapped, a tie over another root; and the index's
    offset in a quantified row over a base at an offset. Written from the e2c4_* text and probe55k
    (ptr_spec_forall_two_args_one_root.c and its twins), with the three proofs as before (refusing twins on
    REAL text, fixtures under scripts/testdata/part_c/; lintcmp of e2-lint44 against the new lint and against
    the frozen base over vir-il64, vir-il68, vir-il72, probe55k and the old corpus = the local lane's
    build/e2s3-base/regen, read-only: no real file newly refused, every newly clean line explained;
    lint_mutate classes: the tie set to `true`, each class's offset dropped from the tie, the offsets
    swapped, the index's offset dropped: none clean under the new lint; say how many were clean under
    e2-lint44). The lowering's own mutations C4-T0 and C4-T1 (build/m4.5e2/il/c3-mutations.md) are these
    edits: say whether the lint refuses each mutant's text. What the zero form's tie rule already checks stays
    byte for byte; if the tie can only be read by touching a guard, amount, kept-flag or offset-zero rule:
    STOP on it and describe it.
 3. THE AMOUNT PATCH EXTENDED ON THE COPY (never applied): (a) re-base amount.patch and amount-twins.patch on
    e2-lint44 + your item 2 (they must apply cleanly to the worktree's scripts/ as it is when you hand back);
    (b) the STRUCTURE MINIMUM (`_struct_range_minimum_ok`): now that e2c3b5_x3b_* give real text, the same
    production for a read range over structures at an offset, under the same gating (reachable only inside
    the window of a call to a callee with an offset range, for that group's base and bound offset local; T
    one identifier; every perm term of the first element's leaves at the same T), with the same proofs as
    report 4's item 3 (the zero-plus-local-all class over the old corpus: 0 clean; the any-identifier variant
    as the teeth; mutants on the newly admitted lines; lintcmp: the only gone lines are amount lines of calls
    of a reads range at an offset, each file named); (c) with the patch applied on the copy: the list of
    item 1 again: which files are still refused, and why.
 4. NOT RUN before: the full `python3 scripts/test_lint_viper.py` on the final lint of this instance, and
    the call and loop mutation classes over the amount files with the final patch (on the copy).
Snapshot your scripts/ files when item 2's rule is proved (names from refs/tmp/e2-lint45; the patch is in no
snapshot). Hand back when items 1 to 4 are done or at about 40 minutes with the state file exact; item 1's
list goes into the report even if nothing else is finished.
Report 5 (build/m4.5e2/lint-owner-report-5.md): item 1's list FIRST; P5: what it checks and what it does not,
the three proofs' numbers; the patch as it stands (files, how to apply, what it admits, what stays refused);
every admission by name; every run with its command, as "local"; the lint's md5; the next free snapshot name.
