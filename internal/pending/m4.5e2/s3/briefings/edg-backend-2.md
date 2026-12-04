[Read build/m4.5e2/briefings/common.md first: it is the first half of this briefing.]

Your role is edg-backend (instance 2). Yours: src/backend/**, src/driver/**, include/cerastes.h, the build
system, scripts/box_lane.sh, scripts/check.sh, the box lanes, the baseline, every composed snapshot, end-to-end
probe, joined proof and flip proof, internal/encoding.md and the developer guide's paragraphs. Never yours:
tests/, scripts/lint_*, scripts/testdata/, src/vir, src/viper. Your lane is ~/cerastes-e1e2/edg.

You continue from build/m4.5e2/edg-backend-state.md; read it first, then build/m4.5e2/edg-backend-report-2.md
(your predecessor's: the encoder half is in the worktree's src/backend/encode.cpp, gate closed, proved neutral
as refs/tmp/e2-edg40; section 2 is its probe for question 510). Read record 0065 items 1, 7, 8, 9 and 10 WITH
their paragraphs "Amended before Part C's code (session 3 ...)": they are new since the encoder half was written
(the record's last commit is a451ef9f). Read internal/pending/m4.5e2/s2/edg-backend-report-5.md sections 0, 1
and 6 (how the half holds the offset; its helpers; its questions Q1 to Q7, all now answered).

The box table in force is `window` (32 a lane) until 05:00 UTC. Another tenant loads the box heavily (load
average over 1000 at 21:13 UTC): no time decides anything.

Task 3, the encoder half brought to the record as amended (gate kPointerArithmeticAnnotations stays FALSE in the
worktree and in every snapshot but the "o" probe trees):
(a) Question 510 (record item 7, the paragraph "A global or `static` array plus a constant in a `check` or a
    loop invariant"): BUILD BOTH HALVES. The folded and the written spelling of one expression get one verdict.
    The value form: annotation_position() and its two refusal helpers take the offset-only flag and test
    `const_depth > addr_const` for the offset form (pdiff and the orderings keep `const_depth == 0`; an integer
    constant folded from addresses, `g + 1 != NULL`, `&g[1] < &g[2]`, stays refused). The argument form: a
    folded address constant as the pointer argument of a quantifier or a pure application is peeled to its
    ORIGINAL expression and the UNCHANGED argument-form test (offset_argument_form, offset_argument_ok) is
    applied to that original, with argument_top the original's top node, so `sum_to(g + 1, 3)` and
    `sum_to(&g[1], 3)` get the verdict `sum_to(g + n, 3)` gets, and a nested original `sum_to((g + 1) + 1, 2)`
    is refused as the written nested form is. Probe on the open tree, both modes: the 18-file matrix of report
    2 again, plus the nested original, plus `check(g + 1 != NULL)` (must stay refused), each alone, first
    conjunct and later conjunct. You MAY run `scripts/cerastes-fe.sh --il_display` on two of the probes (the C23
    later conjunct and the application argument) in lane edg to confirm in the IL that the front end hands an
    address constant there and a padd elsewhere; quote the excerpt in your report (a later il-analyst puts it in
    internal/il-inventory.md).
(b) Question 511: `owns(p[0])` against `owns_range(p, 1)` as a requires/ensures pair (either direction) is
    refused with a text of its own (they name the same range: write the pair with one spelling), not "another
    count or offset". `owns(p[i])` against `owns(p[i])` or `owns(*(p + i))` stays a pair.
(c) Question 512: a CONSTANT NEGATIVE offset is refused at its C line in the base of a range or element atom
    (`owns_range(&p[-1], n)`, `owns_range(p + -1, n)`, `owns(p[-1])`) and in the pointer argument of a
    quantifier or pure application (`&q[-1]`, `p + -1`), with `p - k`'s home (M8, record item 1). The VALUE form
    (`result == p + -1`) is NOT refused. A symbolic k is not the encoder's.
(d) Question 515 (record item 1's new row, item 7's last bullet): in a CONTRACT, `p ± i` as a value, a pointer
    difference and a pointer ordering inside a count, an atom's offset, an index or a quantifier's trailing
    argument are refused (M8 text). Your predecessor's gate table says they are "never built": confirm each of
    the four positions with one probe (`owns_range(p, q - p)`, `owns_range(p + (q - p), n)`, `p[q - p]` in a
    requires, a trailing quantifier argument `q - p`) and make the text name M8 and items 1 and 7.
(e) Questions 508 and 509 are as built (k + p, p - c arguments, C++'s &*(p + c), a pure function's own
    contract: all refused); check that each text names its home as record item 1 gives it.
Proof for Task 3 (closed gate): your build; scripts/rejections.py --base build/e2s3-rejected-base.txt identical;
regen_vpr.py and vprdiff.py against the baseline: no difference. Snapshot refs/tmp/e2-edg43 (closed) and
e2-edg43o (open, probes only). The gate-open probes' outcomes go into your report as a table (file, mode,
outcome, first text).

Task 4, the offset as a VIR operand, ONLY when build/m4.5e2/il-analyst-state.md names the snapshot
refs/tmp/e2-il40 (the il-analyst's C0a: Builder::range_atom(kind, ptr, count, amount, loc, offset = nullptr),
vir::range_offset(), same_range_offset(); the Builder drops a constant-zero offset to absent). If it has not
landed when Task 3 is proved, hand back and say so; the next instance does it. When it has: NEVER check out,
restore or edit src/vir or src/viper in the worktree (the il-analyst is working in those files right now, and
the worktree's copies are at or beyond e2-il40, so your local build already sees the new Builder); for the lane,
build the composed tree from the two refs with git commit-tree (the tree of e2-il40 with your encode.cpp);
replace the side map (atom_offset_,
set_range_offset, range_offset, same_range_offset) by the operand, through make_range_atom alone; the encoder's
own pair test in finish_atoms and apply_owning's merge read the operand. KEEP the final refusal at the end of
finish_atoms ("has no lowering yet") until the orchestrator says the lowering's C3 has landed. Proof: closed
gate, rejections identical, regen identical. Snapshot refs/tmp/e2-edg44.

Report 3 (build/m4.5e2/edg-backend-report-3.md): what changed by function; the two proofs' outputs; the probe
table; the IL excerpt; the gate table brought up to date (for each refusal the encoder makes, what stands behind
it in check.cpp: the il-analyst's C0 is adding those rules now, named in build/m4.5e2/il-analyst-report-1.md
section 4); your state file ready for a fresh instance.
