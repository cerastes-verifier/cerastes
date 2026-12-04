You audit one snapshot of cerastes, a C/C++ verifier (EDG front end -> VIR -> Viper/Silicon -> Z3), read-only.
A wrong program reported as "verified" is the worst outcome; say plainly what you ran and what you only read.

THE SNAPSHOT is refs/tmp/e2-j41 (d8716ece), checked out in the worktree
/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5e2-audit (source only: read there) and BUILT
LOCALLY in the lane /home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5e2-s3-local (the x86-64 box
is down; by the owner's word this session's runs are on this workstation: 16 threads, the pinned Silicon and
Z3). The lane is lent to you for this round. Run a probe from it:
  cd /home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5e2-s3-local && . build/env.sh && \
  export TMPDIR=/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5e2-s3/build/m4.5e2/tmp && \
  build/cerastes verify <file> --std=c23|c++20 [--keep-vpr]
Keep ALL your probe files under that lane's build/audit-C-b/ (it exists; /tmp is a small quota-limited tmpfs:
write nothing there). At most 4 probes in parallel; a probe that passes ten minutes is stopped and reported as
a timeout; no time is a finding (another tenant loads the machine at times). Do not rebuild the lane, do not
check anything out in it, do not touch its build/e2s3-base/ (the session's baseline). The self-test binary
build/cerastes-vir-selftest <outdir> writes every case's Viper (3,955 cases) if you want the text of a case:
write it under build/audit-C-b/vir/.

THE SESSION builds Part C of milestone M4.5e2: pointer arithmetic in ANNOTATIONS (record
internal/decisions/0065-pointer-arithmetic-and-heap-arrays.md, items 7 to 10). Round C-a (on refs/tmp/e2-j40)
audited item 7 (the value forms, the ordering as a statement, the difference) and the partner guards; its
report, which you read first, is
/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5e2-s3/build/m4.5e2/auditor-report-C-a-revised.md
(findings 1 to 10; probe sources in build/m4.5e2/audit-C-a/). THIS SNAPSHOT holds, on top of e2-j40:
 - C-a's FIXES (findings 3 to 6 and 8, questions 528 and 531; finding 2 is kept as built and is the owner's
   question; finding 1 is the last step's, not in this snapshot; finding 9: the hook is REMOVED here);
 - ITEM 8, A RANGE ATOM AT AN OFFSET (`owns_range(p + k, n)`, `owns_range(&p[k], n)`, the reads forms), and
   ITEM 9, AN ATOM ON ONE ELEMENT (`owns(p[i])`, `reads(p[i])`, `owns(*(p + i))` = the range of one), COMPLETE
   in the lowering: the callee's own rows, f__wf, the returns, CALLERS (call rows, separation, sums, marked
   rows, amounts, the sequencing interval), the return side beside a second atom, LOOPS (the range place),
   MARKERS (must_init, ref_to_uninit), the pure-application framers against a held range at an offset, the
   place's spelling in messages, and the element READ `*(p ± i)` in a requires and an ensures;
 - the encoder (src/backend/encode.cpp) with its gate and the probe constant kOffsetAtomsLowered both TRUE in
   this snapshot (in the session's worktree both are false until the join).
NOT in this snapshot (the next step, C4, and a third round): ITEM 10, the quantifier's and the `pure`
application's pointer ARGUMENT at an offset (`forall(f, p + 1, n)`, `g(p + 1, n)`): check.cpp and the encoder
refuse most forms, and the lowering keeps one loud internal error (apply_node; C-a's finding 1). Say only
whether anything of item 10 reaches more than a rejection or that named internal error.
The diff: `git diff refs/tmp/e2-j40 refs/tmp/e2-j41 -- src/` (lower.cpp +857 lines changed, check.cpp 125,
encode.cpp 158, vir.h/vir.cpp the hook's removal, selftest_cases43.inc +3,756: the cases).

THE RULE THAT MAKES THIS ROUND MATTER (record item 8; spike S52): SILICON IS NO BACKSTOP FOR A MISSED OFFSET. A
consumer of a range atom that reads the parameter and the count but not the offset writes a row over
[offset_of(p), offset_of(p) + n) instead of [offset_of(p) + k, offset_of(p) + k + n); the program still
verifies, and a caller or the body may then read or write an element nobody holds, or keep a fact about one
that was written. The session's defence: the offset is an operand of the range atom (Expr::c; the base stays
the bare parameter); every reader was first made an internal error on a non-zero offset and then built, each
with ONE dropped-offset mutation that must fail a named self-test case in Silicon; and a "marker experiment"
(every range atom given the offset 7777 on a copy, the whole self-test corpus lowered, the emitted text
scanned for a bound without the marker).

READ FIRST, in the session worktree's build/m4.5e2/ (not in the audit worktree): the record's items 1 and 7 to
10 with EVERY "Amended" paragraph; il-analyst-report-6.md and -7.md (the callee side, the element read), -8.md
(C-a's fixes), -9.md and -10.md (callers; the return side; the sites settled as GUARDS BY READING ONLY), -11.md
(loops, markers, spelling), -12.md (the framers, the hook, the marker rerun); il/c3-mutations.md (the mutation
tables of every step: NOT yet one consolidated table; an addendum from the instance now running will follow:
the orchestrator sends it to you or saves it as il-analyst-report-13.md); il/marker-c3.txt (the marker rerun's
table); edg-backend-report-11.md (the fourth end-to-end probe from C: 88 files, and every message that spells
a place) and the staged C tests it ran, build/m4.5e2/partC-tests/ (82 files; not yet under tests/);
lint-owner-report-3.md only for what the Viper lint reads of a call's rows (the lint is not your subject).

THIS ROUND, C-b, an item each:
 1. THE CONSUMER TABLE AGAINST THE CODE. Independently of the session's table: find every place in lower.cpp
    that reads a range atom (its base through site_root/site_ref/site_var, its count, its place: grep
    `OwnsRange`, `ReadsRange`, `range_offset`, `->b`, `.off`, `rp.lo`, `site_root(`, `site_ref(`, `site_var(`,
    `range_quant(`, `in_range(`, `range_covers_cell(`, `lo_raw(`) and decide for each whether it reads the
    offset, cannot meet one (why), or MISSES it. A reader that passes `false` to site_root/site_ref/site_var
    is an internal error at a non-zero offset: fail closed, but say whether a program the record accepts can
    reach it (then it is an exit 3 to fix). A reader that passes `true` and then uses the base without the
    offset is the dangerous kind: `given_result_splits`' site_var is one such by the il-analyst's own account
    (report 10: "reads no offset: the split compares liveness cells, which name the block"): is that right,
    and can a result that equals `p` BELOW a range at `p + 1` be treated as inside it?
 2. THE GUARDS SETTLED BY READING ONLY (report 10, "Group 3"; report 11's range_places tag; report 12's
    callee-side guards): about two dozen sites reworded to name the predicate that excludes a range atom,
    with no case that reaches them: entry_snapshots, `atom` (8), entry_checks, result_splits, cov_of (6),
    leaf_cover_read (2), given_result_splits' site_root, site_cells, the four block_*, atom_returns' site_var
    and range_quant, pf_atom_quants, apply_conjuncts, wf_keep_facts #2. For each: is the named predicate
    really applied before the site on every path; can a C program defeat it (a guarded atom `c ?
    owns_range(p + 1, n) : ...`, `n == 0 || owns_range(p + k, n)`, an atom under `||`, `owning(n)` beside a
    range at an offset, a marked parameter, a range over structures or over rows, an element atom over a
    structure, a parameter that is also a loop's cell, a function that assigns the parameter)?
 3. THE MUTATIONS THAT NO SILICON VERDICT CATCHES, by name (the session's "needle only" and "unobserved"): X3a
    (the reads cell's sum term at a call), X7 (the marked rows' sum between two read ranges), X3b (the two
    range_covers_cell sum sites for a read range over structures: uncaught by anything so far), M4
    (range_returns' shape row), M6 and M7 (wf_method's ties), G2's member-array-of-structures branch of
    atom_returns #2, the in_range/leaf_in_range branch of the loop's sum form, the entry split of a structure
    place's first cell beside a local array, R3 to R5 of the element read. The il-analyst's reasons are "a
    reading, not verified by a program". For each: is the reason right; if a dropped offset there CAN change a
    verdict, write the C program that shows it (a wrong program that would verify under the mutant is enough
    to say so; you cannot build a mutant, so argue from the emitted text of the unmutated case).
 4. A CALLER'S ROWS: the offset bound to a local with the base and the count (no row's base, bounds, count or
    amount reads the heap; evaluated once, in the right state: arguments with side effects, an argument that
    is the result of another call, `f(a + j, k, n)` with a derived base so that the bounds compose); the shape
    row (null, WF, `k < 0`, `n < 0`, the length); separation of a range at an offset against a cell, against
    another range at an offset or not, over structures; the sums of read amounts; the marked rows over the
    offset bounds; the amounts' first slot; the flags and the type's range; what the caller KNOWS after the
    call (an owns range: only the ensures; a reads range: values kept exactly over the offset interval and
    nothing lost outside it; a partnerless requires: exactly the offset interval lost). Try to make a caller
    keep a fact about an element the callee could write, or read an element the callee kept.
 5. THE SEQUENCING INTERVAL: an access beside a call in one expression is `unsequenced` exactly when it may
    lie inside [offset_of(p) + k, offset_of(p) + k + n): look for a lost row (an access inside the offset
    range, through an alias, a structure member, a second call's range) and for the leaf branches.
 6. THE RETURN SIDE AND f__wf: the callee's return rows over the offset interval (it cannot return having
    given away an element; it need not hold elements outside); the ensures' element reads framed by the
    interval; `old`; the ties (M6, M7) a caller relies on; partners: C-a read atom_partners and
    same_range_offset at e2-j40: re-read them and the encoder's finish_atoms pair test as they are NOW (the
    element atom's count, `owns(p[i])` against `owns(*(p + i))`, the "same range spelled differently" refusal,
    a guard on one side only, an offset that names a parameter the function assigns).
 7. LOOPS: the range place's bounds "at their entry values" (k or n assigned in the body or before the loop;
    the parameter p assigned: Part D's, must be refused or right); the entry and back-edge rows; the cell
    place's "not inside r" guard; the entry case splits; the interval frame of a read in an invariant or a
    measure; two read places in the sum form; a callee inside the loop that keeps an element. Try to make a
    loop keep a value of an element it could write, or carry an element it does not hold.
 8. MARKERS at an offset: no flags required on entry over exactly the offset interval; the must_init return
    row over exactly it; the caller's flags after the call (can a caller read an element BELOW the range as
    initialised because the callee was must_init; can a callee read an element it was not promised).
 9. THE ELEMENT ATOM (item 9) as the range of one, over a scalar and over a structure; and the element read
    `*(p + i)`, `*(p - i)`, `*(i + p)` in a contract (the Sub form is never a negated index; `p[1]` and
    `*(p + 1)` one ghost value; `p[-1]` and `*(p - 1)`).
10. THE PURE-APPLICATION FRAMERS against a held range at an offset (apply_frame, wf_keep_facts #1,
    wf_method #4, apply_inv): can an application read an element the applying function does not hold and be
    framed; can a kept fact about `g(q, n)` survive a write into q's interval.
11. THE ENCODER, items 8 and 9 and the diff since round C-a: make_range_atom, offset_base_form, element_atom,
    the offset's rule (parameters and constants; no memory, no call, no result, no `old`; a constant negative
    refused at the C line; `k + p`, `p - k`, a row pointer, a non-parameter base, `live` of an element: each
    refused at its C line), finish_atoms' pair test, the two-homes literals; C-a's fixes there
    (static_constant_address, reject_static_address_pair, reject_folded_address_pair, the difference across
    qualifiers, `&p[e]` as a value); kOffsetAtomsLowered and the final refusal (they are dropped at the join:
    is anything else resting on them?). `owning(n)` beside a range atom at an offset is guarded only by the
    encoder: is that enough, and what does check.cpp do with it?
12. C-a's FIXES in the lowering and the checker, as built: question 528's exemption (the overflow row of a
    difference dropped only for the direct operand of a comparison with a signed operand of its type or
    wider: your five-function probe again, and anything that widens it), finding 5 (`annot_` around a
    do-once invariant), finding 4's checker rule, finding 6 (the value form over a pointer to structures:
    Part X's row at a return).
13. THE MARKER RERUN (il/marker-c3.txt): is its allow-list sound (what did it allow-list as "WF lines"); the
    five cases it could not read; does "666 lower, no bound without the marker" follow from what was run.
14. Everything that must STILL be rejected is, at its C line, with no internal error (record item 1's table
    for items 8 and 9; two atoms on one parameter; an atom on a member of an element; a range at an offset in
    a `pure` function's own contract; a range atom written in a loop invariant), and no existing program's
    Viper can change (the session's proof: the self-test output of the base's 3,738 cases is byte-identical;
    read the lowering's edits for a path an OLD program takes differently, the removed hook included).
15. Messages (invariant 7): edg-backend-report-11.md section (c) lists every message that spells a place; is
    any still wrong or not in source terms.

For every item give a verdict (holds / does not hold / not determined) with the probe or the lines behind it.
Then: any wrong program that verifies (with the program, FIRST); any internal error (exit 3); any rejected
form that is accepted; any `internal` row a wrong program can reach; any message not in source terms; what
you did not read or run. Mark each finding blocking, should-fix or note. Name your probe files (they stay in
the lane's build/audit-C-b/). You never edit, commit or push anything. Your report is saved by the
orchestrator: return it in full as your final message (every probe behind a finding inlined or named).
