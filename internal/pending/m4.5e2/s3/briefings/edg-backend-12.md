[Read build/m4.5e2/briefings/common.md first, then build/m4.5e2/briefings/local-fallback.md, which replaces
every "on the box": by the owner's word this session's runs are on this workstation.]

Your role is edg-backend (instance 12). Yours: src/backend/**, src/driver/**, include/cerastes.h, the build
system, the local lane, every composed snapshot, end-to-end probe and joined proof, internal/encoding.md and
the developer guide's paragraphs. Never yours: tests/, scripts/lint_*, src/vir, src/viper.

THE SESSION WORKTREE IS BEING BUILT IN BY THE IL-ANALYST (audit fixes). You work on a COPY in the local lane
(/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5e2-s3-local, free at refs/tmp/e2-edg54) and
do NOT touch the session worktree's src/ in this instance at all (its encode.cpp, blob ff0b1784, stays the
closed form until the join, which a later instance makes).

You continue from build/m4.5e2/edg-backend-state.md; read it first, then build/m4.5e2/edg-backend-report-12.md
and -report-11.md (the fourth probe: 88 files; run50.sh, cmp50.py). Since then:
- the il-analyst has proved refs/tmp/e2-il72: C4 IS WHOLE in the lowering and the checker (record 0065 item 10:
  a quantifier's and a `pure` application's pointer argument `p + c`, `&p[c]`, `a + c`, `&a[c]` with an
  INTEGER CONSTANT c >= 0; two arguments over one root; a global or `static` array plus a constant in a
  `check` or an invariant; a non-reading callee applied to `p + c`: audit C-a's finding 1; refused with M8
  texts: `p - c`, a VARIABLE offset `p + k`, a negative constant, a global root in a contract; a `pure`
  function's own contract: M4.5f1). Every loud site of Part C is gone from the lowering. Still to come there
  (the instance now running; no change to what the encoder passes): the fixes of audit round C-b (an exit 3
  with a block site beside a range at an offset; message wordings);
- record 0065 item 10 is amended (commit a92b4b29): the argument's offset is a constant;
- question 537 (the advisor): THE ENCODER IS FINISHED FOR W1: no evaluator, no refusal of operator
  expressions over constants; `p + (0 - 1)` is decided in check.cpp or becomes a recorded limit;
- the staged test set is 94 files (build/m4.5e2/partC-tests/memory/ and memory/negative/) + 6 doc examples
  (partC-tests/doc-examples/memory/): build/m4.5e2/test-mutator-report-7.md lists the 12 newest, whose F1 rows
  (a block site beside a range at an offset) wait for the il-analyst's fix (exit 3 today: expected).

Task 14:
(a) THE FINAL FORM OF THE ENCODER, on your copy: the probe constant kOffsetAtomsLowered and the final refusal
    it guards ("has no lowering yet", at the end of finish_atoms) are REMOVED; the gate
    kPointerArithmeticAnnotations is OPENED the way session 1 opened the gates of Parts A and B at their joins
    (say what that was: the constant removed with its tests, or set true); every item 10 refusal the encoder
    still makes is re-read against what the lowering now builds (forall_site, forall_base_ok, the pure
    application's argument rules: the encoder must pass exactly `p + c`, `&p[c]`, `a + c`, `&a[c]` with a
    constant c >= 0 over the bases the record accepts in each position, and refuse `p - c`, a variable
    offset, a negative constant, C++'s `&*(p + c)` (record: stays rejected in C++, accepted in C23 where the
    front end folds it; say what you see), a global root in a contract, a `pure` function's own contract);
    the three texts that say item 10 is "built by M4.5e2's Part C" re-read (true now: is each still
    reachable, and for what); the marker-over-rows text (about L5672) re-pointed to M8 (theme (e)); any
    literal of the plan's 5.6 in-scope list not yet re-read.
(b) Compose refs/tmp/e2-edg55 = e2-il72's tree + that encoder (the JOIN CANDIDATE's encoder on a lowering tree
    that one more instance will replace), build it in the lane, and run THE FIFTH END-TO-END PROBE over EVERY
    staged file (94 + 6; a fresh unedited copy under build/m4.5e2/edg/probe55/), both modes where the
    `// mode:` line has both, `--keep-vpr`: per file and mode MATCH / MISMATCH (the missing row, the extra
    error with category, line and message IN FULL) / exit 3 (the site string). FIRST in the report: anything
    that VERIFIES against a registered error or rejection row; any exit 3 other than F1's "a range permission
    atom at an offset reached site_root" (the block-site files). Then: the 15 files that waited for C4, one
    by one (for a mismatch say whether the program or the row looks at fault: the test-mutator registered
    them from the record before C4 existed; in particular a variable offset or a form the amended record
    refuses); the 12 newest files; against report 11: any file that changed its outcome.
(c) The messages: every distinct message of the run that names a quantifier's or an application's argument at
    an offset, quoted in full with file and line, and whether it is in source terms.
(d) Kept Viper under build/m4.5e2/edg/probe55k/ (flat, INDEX.md): "PROBE55 KEPT VIPER READY" in your state
    file (the lint-owner reads the quantifier's tie and the calls from it).
(e) NO neutrality proof and NO joined proof in this instance (the lowering tree will change once more; the
    plan forbids a run on a build a queued fix replaces): the next instance makes the join on the final
    snapshot. Write its exact recipe into your state file (the encoder's final file kept as
    build/m4.5e2/edg/encode55.cpp with its diff against blob ff0b1784; the compose script; proof-local.sh; what
    is EXPECTED to differ from the baseline at the join: only the rows Flips C names: the plan's section 11,
    line "C:", and the four staging pins the owner retired with question 501).
(f) internal/encoding.md: fold build/m4.5e2/edg/encoding-partC-draft.md into a DRAFT of the section as it will
    be committed (still a file under build/m4.5e2/edg/, not internal/ yet), with item 10 filled in from
    probe55k (the quantifier's index with the offset, the tie between two classes over one root quoted from
    emitted text, the application's argument and its frame), and the reads_range call rows your predecessor
    said were not quoted.
(g) Leave the lane at e2-edg54 (closed), built, clean; "LOCAL LANE FREE at e2-edg54" in your state file.
Report 13 (build/m4.5e2/edg-backend-report-13.md): (a) with each change and the precedent; (b)'s table; (c);
(e)'s recipe; every run with its command, as "local".
