[Read build/m4.5e2/briefings/common.md first, then build/m4.5e2/briefings/local-fallback.md, which replaces
every "on the box": by the owner's word this session's runs are on this workstation.]

Your role is edg-backend (instance 11). Yours: src/backend/**, src/driver/**, include/cerastes.h, the build
system, the local lane, every composed snapshot and end-to-end probe. Never yours: tests/, scripts/lint_*,
src/vir, src/viper.

THE SESSION WORKTREE IS BEING BUILT IN BY THE IL-ANALYST RIGHT NOW (C4). So you do NOT edit
src/backend/encode.cpp in the session worktree while you work: you work on a COPY in the local lane
(/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5e2-s3-local: the audit round that borrowed it
is over; it stands at refs/tmp/e2-j41 = e2-il69's tree + the PROBE encoder, built; its build/audit-C-b/ holds
the auditor's probes: leave that directory alone, read it), and only at the end, when the file compiles and
your probes pass, you put the finished file into the session worktree in ONE `cp` (with both constants FALSE:
the closed form), so that the il-analyst's next build sees a whole, compiling file.

You continue from build/m4.5e2/edg-backend-state.md; read it first, then
build/m4.5e2/auditor-report-C-b.md IN FULL (audit round C-b on e2-j41; its probes are copied to
build/m4.5e2/audit-C-b/{p,r,s,x,mut}/), and record 0065 items 1, 8 and 9 with their amendment paragraphs
(questions 511 and 512).

Task 13, THE ENCODER'S FIXES OF ROUND C-b (each with its probes, before and after):
 1. W1: A CONSTANT NEGATIVE OFFSET IS REFUSED BY ITS VALUE, NOT BY ITS SPELLING (record item 1, question 512:
    refused at its C line). Today `negative_constant_offset` (encode.cpp about L14269) tests a literal or a
    negated literal only, so `owns_range(p + (0 - 1), n)` is accepted, its requires is unsatisfiable and the
    function verifies whatever its body does (auditor probes r50.c, r18.c). Refuse every offset (a range
    atom's base, an element atom's index, a quantifier's or application's argument: the three places question
    512 names) whose expression is an integer constant expression with a negative value, however it is
    written: use what the front end gives (its folded constant value of the expression node, if the IL has
    one: say what the IL shows for `0 - 1`, `-(1)`, `(int)-1`, `1 - 2`, an enumerator with a negative value,
    `sizeof(int) - 8`, a `const int` or `constexpr` object), and do not write a constant evaluator of your
    own: where the IL gives no value, say so and leave that spelling to the lowering's `0 <= k` (list the
    spellings left). Probes: r50, r18, `&p[0 - 1]`, `owns(p[0 - 1])`, `reads(*(p + (0 - 1)))`, and that
    `p + (2 - 1)`, `p + (0 + 1)` and a symbolic `p + (n - n + 1)` are still accepted (r01).
 2. F4: `requires(owns(p[i])) ensures(owns_range(&p[i], 1L))` and `owns(p[0])` against `owns_range(p, 1L)` are
    MATCHED (r39.c, r40.c), while with `1` they are refused with the "spelled differently" text (r38.c). The
    record (item 9, question 511) says an element atom against a range atom is refused, never matched:
    finish_atoms computes `respelled` (about L17105 to 17116) but still sets the partner when same_pure_expr
    holds. Refuse whenever one side is an element atom and the other a written range, with the 511 text.
    `owns(p[i])` against `owns(*(p + i))` still pairs (r41 and the staged ptr_spec_elem_atom_get_set.c).
 3. The stale homes and texts: the row-base clause (about L2972: a row as the base of a range is "M4.5e2";
    the plan's Flips C line gives M8); any other text of yours that names M4.5e2 for a form record item 1's
    table sends elsewhere. List each change. (The three texts that say item 10 is "built by M4.5e2's Part C"
    become true when C4 lands: leave them.)
 4. For the record (no change asked): a `bool` offset (`p + true`, `p + b`) verifies with offset 0 or 1 and
    an enumerator is accepted in C and refused in C++ (auditor r49, r51, r08, r09, r52): say in one paragraph
    what the encoder does with a bool, an enumerator and an enumeration parameter as the offset, in each mode,
    and that it is the subscript's rule (record item 2).
PROOF, in the lane on your copy: (i) a probe build (both constants true): the auditor's r-probes named above
and their neighbours, every file of build/m4.5e2/edg/probe53/ again (run50.sh, cmp50.py: no file may change
its outcome against report 11 except by a fix above: say which); (ii) the closed form (both constants false)
composed on e2-il70 as refs/tmp/e2-edg54 and proved neutral against the local baseline with proof-local.sh
(self-test 0 problems, the baseline's files identical, rejections identical, regen 7,832 identical).
Then the ONE `cp` of the closed file into the session worktree; say its blob. Leave the lane at e2-edg54
(closed), built, clean; "LOCAL LANE FREE at e2-edg54" in your state file.
Report 12 (build/m4.5e2/edg-backend-report-12.md): each fix with the lines changed and its probes' outputs;
the spellings of a negative constant left to the lowering; (i) and (ii); every run with its command, as
"local". State file ready for the instance that makes the final composition.
