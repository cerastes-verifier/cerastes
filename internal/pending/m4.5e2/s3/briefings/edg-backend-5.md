[Read build/m4.5e2/briefings/common.md first, then build/m4.5e2/briefings/local-fallback.md, which replaces
every "on the box": the box is down and your runs are local single-file probes in the local lane.]

Your role is edg-backend (instance 5). Yours: src/backend/**, src/driver/**, include/cerastes.h, the build
system, scripts/box_lane.sh, scripts/check.sh, the lanes (the local lane included), every composed snapshot,
end-to-end probe, joined proof and flip proof, internal/encoding.md and the developer guide's paragraphs. Never
yours: tests/, scripts/lint_*, scripts/testdata/, src/vir, src/viper (the il-analyst is editing them in the
session worktree right now: never check out, restore or edit them there).

You continue from build/m4.5e2/edg-backend-state.md; read it first, then build/m4.5e2/edg-backend-report-5.md
(the encoder as it stands: refs/tmp/e2-edg48, closed, composed on e2-il53; the local lane
/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5e2-s3-local and how to use it). Since then the
il-analyst has PROVED (Silicon, locally) refs/tmp/e2-il57 (C3 Step B1: a function whose OWN contract holds a
range atom at an offset is lowered complete: its requires and ensures, its body's accesses, its return rows,
f__wf; a CALLER of such a function, loops over it, markers and the pure framers are still loud internal errors)
and refs/tmp/e2-il58 (the element read `*(p ± i)` and `cerastes_old(*(p ± i))` in a requires and an ensures).
Read build/m4.5e2/il-analyst-report-7.md's summary of both.

Task 7, the end-to-end probe of the CALLEE'S SIDE of items 8 and 9 and of the element read, and real emitted
text for the lint-owner (who starts its rules from your kept Viper):
(a) Compose refs/tmp/e2-edg49 = e2-il58's tree with the session worktree's encode.cpp (closed; it must equal
    e2-edg48's blob faa05656) and refs/tmp/e2-edg49p = the same with the gate OPEN and the encoder's FINAL
    refusal at the end of finish_atoms ("a range or an element atom at an offset has no lowering yet")
    SWITCHED OFF BY A PROBE-ONLY EDIT (a constant like the gate's, false in the worktree: add
    `kOffsetAtomsLowered {false}` beside the gate, test it there, and set it true in the `p` tree only; say the
    exact lines). In the worktree and in every closed snapshot both constants stay false: nothing new is
    accepted. Never name a `p` or `o` tree as a candidate for a commit.
(b) In the local lane on e2-edg49p, single-file `build/cerastes verify <file> --std=<mode> --keep-vpr`, both
    modes, from the test-mutator's set (build/m4.5e2/partC-tests/memory/ and .../negative/; copy them to
    build/m4.5e2/edg/probe49/; do not edit them and do not put them under tests/): the files whose functions
    have NO CALLER of an offset-range function work today; a file with a caller will stop at a loud internal
    error (exit 3: "... reached call_atoms ..."): report it as "caller: C3 B2", it is expected, and if the file
    has callee-only functions, make a COPY cut down to them for the probe (named *_calleeonly.c, kept under
    probe49/ only) so that the callee's text exists. Files: ptr_spec_range_offset_get_set.c,
    ptr_spec_range_offset_var.c, ptr_spec_elem_atom_get_set.c, ptr_spec_elem_atom_zero.c,
    ptr_spec_offset_struct.c, and the negatives ptr_spec_range_offset_write_wrong.c,
    ptr_spec_range_offset_read_below_wrong.c, ptr_spec_elem_atom_other_element_wrong.c,
    ptr_spec_reject_partner_offsets.c, ptr_spec_reject_range_forms.c, ptr_spec_reject_elem_forms.c,
    ptr_spec_reject_negative_constants.c; and two programs of your own for the element read:
    `requires(owns_range(p, n) && n > 2 && *(p + 1) == 0)` with `ensures(*(p + 1) == cerastes_old(*(p + 1)) +
    1)` over a body that increments p[1], and its wrong twin.
    Then, as a regression of item 7 after the encoder's fixes: the 15 files of your predecessor's probe
    (report 4's list) once more on e2-edg49o-style behaviour (the same `p` tree is fine), and the
    test-mutator's new pins ptr_spec_reject_static_pairs.c, ptr_spec_local_array_pairs_c.c,
    ptr_spec_local_array_pairs.cpp, ptr_spec_reject_addr_value_positions.c, ptr_spec_reject_diff_qualifiers.c,
    ptr_spec_reject_diff_operands.c, ptr_spec_order_members_wrong.c, ptr_spec_static_neighbours.c.
    For each file and mode: the outcome beside the file's registered `expect:` rows (verified / errors with
    category, line and FULL message / rejected with tag and line / internal error with its text), and whether
    it matches. Anything that VERIFIES against a registered error row, and any exit 3 that is not "caller: C3
    B2" (or, for item 10 forms, the C4 loud site), comes FIRST in your report.
(c) The kept .vpr and .map of every verified or failing run go to build/m4.5e2/edg/probe49k/ (flat, named
    <file>.<mode>.vpr/.map), with a short index (which function shows a requires/ensures pair at an offset, an
    element atom, a structure pointee, reads_range): the lint-owner writes its rules from exactly these files.
    Write "PROBE49 KEPT VIPER READY" into your state file when they exist.
(d) Still NOT RUN while the box is down (list the commands): the closed-gate neutrality of e2-edg49.
Report 6 (build/m4.5e2/edg-backend-report-6.md): (a)'s lines; (b)'s table; (c)'s index; (d). State file ready
for a fresh instance (next: after C3 B2/B3 and C4, the final refusal's constant goes, the gate opens, the
joined proof).
