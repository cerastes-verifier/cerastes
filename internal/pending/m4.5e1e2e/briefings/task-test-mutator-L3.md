TASK L (audit round L3's findings on the lint; build/m4.5e1e2e/auditor-report-L3.md: READ IT IN FULL FIRST;
its probes and mutation tools are copied to build/m4.5e1e2e/audit-L3/, and the lane `audit` on the box holds
its directory build/audit-L3/ with the lint copies and corpora it used: read it host-side).

It goes AHEAD of G3 and G4: finish the G2 proof you are in, snapshot it, then do L1 to L3 below in this
order, each a snapshot of its own, each proved by set-diff as always (the regeneration and the self-test
output stay clean; the audit corpora: every NEW line is where a twin says so). Every change here only
REFUSES MORE or takes an admission back; none of them is to be done by editing an amount, guard or kept-flag
function.

L1. FINDING 1, BLOCKING, in the lint step's item 1 as committed in Commit 8 (the table keyed by type; the
    wrapper `lint_vpr` over `_lint_vpr_once`). In a unit with two allocation tables, the rows of the trusted
    `program_start` that stand after an array of structures are NOT JUDGED: a per-table run that cannot read
    a group stops there ("one report: the rest of the rows are not read", `array_global_group`) and reports
    nothing below it, and `lint_vpr` takes a run with no problem in a group as an explanation of that group
    (`if 0 in counts: continue`). So `ensures false` in place of a later `program_start` row lints clean, and
    Silicon then verifies the file (the auditor's pf/f1_sarr_then_others.c, with its mutants: a second full
    permission of `x`; `false &&`; `|| true`; `k < 5` for `k < 4`; a value permission turned into a flag
    permission). In the auditor's count 1,841 of 2,417 `program_start` lines of 130 real two-table files can
    be replaced by `ensures false` unnoticed. This must be closed, FAIL CLOSED:
    a run's SILENCE about rows it did not read must never count as an explanation. The minimal rule: when a
    run stops reading `program_start` (or any trusted method, or any group) before its end, every row it
    did not read is UNEXPLAINED by that run; a group is cleared only by a run that READ every line of it
    and found no problem. If no run clears a group, it is reported (as today, by the run with the fewest
    problems, plus a line that says the rows after the stop were not read). Look for the SAME pattern
    elsewhere before you finish: every `return ..., problems` / "the rest is not read" early exit that
    `_lint_vpr_once` can take inside a declaration, for every kind of declaration, not only `program_start`
    (the auditor did not measure whether a body or contract rule can be silenced the same way: measure it,
    by its `ensures false` / `assert false` style mutation over the two-table files of the corpora, and
    say what you found).
    Consequence you must expect and report, not avoid: a unit with two global arrays of structures of two
    element types (the auditor's pe/e1, pe/e2, pa/a9: verifying programs) is then REFUSED, because no single
    table's run reads both groups. That is fail closed, it is what the session's base lint did with such
    units, and it is listed (finding 2). Reading each `program_start` group under the table of ITS OWN type
    (so that such units lint clean) is the proper repair: do it only if it is small and you can prove it
    with the auditor's mutants; otherwise leave the refusal and say so.
    Twins, on REAL two-table text (the auditor's f1 and its one-table control f2 are the models; make
    fixtures under scripts/testdata/lint_step/): `ensures false` in each `program_start` group after an
    array of structures; each of the auditor's five other mutants; the same in a one-table unit (already
    refused: the control). The self-test must lint at least one two-table unit's `program_start` (finding 9).
L2. FINDING 3, the boundary of question 357: TAKE ADMISSION (1) BACK. `bound_locals`' `decay_roots` (your
    predecessor's rule for question 390's shape 1, an element copy whose source is an element of a global
    array of structures) makes kept-flag-shaped `assert` rows over a chain of two member steps below a slot
    of a global array clean that were refused before, and ties a matrix global's row to another structure's
    count. No real text has those rows, but the boundary is the owner's and it did not hold by effect.
    Remove the admission whole (the hunk at `bound_locals`, its fixtures' "clean" expectations and its
    tests, which become "refused" pins of the real text real_gelem_copy_global_source and
    real_gelem_copy_member_from_global), so that the shape is again an accepted program whose Viper the lint
    refuses, listed. Show by set-diff that exactly the 22 corpus lines the admission cleared are refused
    again and nothing else changes, and that the auditor's two grafts (finding 3 (a) and (b)) are refused.
    Do NOT cut it back to a narrower admission instead: a narrower rule needs its own audit read, and there
    is no round left for it tonight.
L3. FINDING 2 and admission (2) (the pending-sarr filter in `lint_globals`): it stays; after L1 say what it
    does to the auditor's pe/e1, pe/e2 and pa/a9 (refused, by which line) and that the one-table unit G2
    stays clean with every nearby mutant refused.
THEN G3 (slice 2's lint rules) and G4 (slice 2's tests, the pins, the staging file) as already set.
AFTER G4, IF YOUR CONTEXT ALLOWS, otherwise list it in your report as not done: FINDING 4, the regrouping
weakness where it is still open and where the auditor showed a regrouped clause flips Silicon's verdict:
`program_start`'s ONE-BINDER rows (460 of 491 regrouped mutants clean) and the non-nested length facts of
`alloc_arr_struct_*` (32 of 639); then `alloc_struct_*` and `copy_arr_*` (listed open). Each is the same
raw-text-with-grouping tightening your predecessor made for the array allocations, shown by set-diff with
the auditor's mutants as twins.
NOT yours to change, listed for the record: finding 6 (question 380's tie is by member index and count, not
by type), finding 7 (the older row grammar admits a permission-free guard, a heap-free amount on a marked
`assert` row, and a pair's field given twice: all at guard and amount sites, so the owner's), finding 8,
finding 10.
Report 10 covers G2's proof and L1 to L3; hand back then. Say in its first lines what L1 found about other
early exits.
