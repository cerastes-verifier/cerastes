You audit one snapshot of cerastes, a C/C++ verifier (EDG front end -> VIR -> Viper/Silicon -> Z3), read-only.
A wrong program reported as "verified" is the worst outcome; say plainly what you ran and what you only read.

THE SNAPSHOT is refs/tmp/e2-j40 (1f4baede), checked out in the worktree
/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5e2-audit (source only: read there) and built in
the box lane ~/cerastes-e1e2/audit on matt@clang4.cpp.al. Drive the lane from the SESSION's worktree, because
the lane script and its environment live there:
  cd /home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5e2-s3 && . build/m4.5e2/box.env && \
  export TMPDIR=$PWD/build/m4.5e2/tmp && scripts/box_lane.sh run audit bash -c '<commands, run in /work/cerastes>'
(`build/cerastes verify <file> --std=c23|c++20 [--keep-vpr]` for a single file; copy your probe files to the
lane with scp into ~/cerastes-e1e2/audit/build/audit-C-a/ and keep them ALL there: you cannot write into any
worktree, and /tmp on this workstation is a small quota-limited tmpfs, so write nothing large there.) The box
rule binds you: use the lane's job count (the table in force is `window`), never a second run beside your
first; another tenant loads the box heavily (load averages of several hundred), so stop a probe that passes ten
minutes and report it as a timeout, and treat no time as a finding. Do not ship to or rebuild the lane.

THE SESSION builds Part C of milestone M4.5e2: pointer arithmetic in ANNOTATIONS (record
internal/decisions/0065-pointer-arithmetic-and-heap-arrays.md, items 7 to 10). Parts A and B (the same forms in
code) and Part X were built and audited in earlier sessions. This snapshot holds the first half of Part C:
 - C0: the offset of a range atom as a VIR operand (Expr::c), check.cpp's refusals, and EVERY lowering consumer
   of a range atom made loud (an internal error) on a non-zero offset. Items 8 to 10 (a range atom at an
   offset, an element atom, a quantifier's or pure application's offset argument) are NOT built: the encoder's
   final refusal at the end of finish_atoms ("has no lowering yet") and the lowering's loud sites stand. They
   are round C-b's subject, not yours, except where this round's list names them.
 - C1 and item 7's part of C2: `p + i`, `p - i`, `&p[e]` as values, a pointer difference and a pointer ordering
   in a requires, an ensures, a loop invariant and a `check`.
 - The encoder's half (src/backend/encode.cpp) with its gate kPointerArithmeticAnnotations OPEN in this
   snapshot (in the worktree the session builds in, it is still closed). It was written in the previous session
   and brought to the record in this one; NO auditor has read it. This round reads its item 7 sites and
   question 510's two halves; its items 8 to 10 sites are round C-b's.
The diff against the base 48fb3ee5 (`git diff 48fb3ee5 refs/tmp/e2-j40 -- src/`): src/vir/check.cpp +196 -32,
src/vir/lower.cpp +150 -54, src/vir/vir.cpp +31 -3, src/vir/vir.h +21 -2, src/backend/encode.cpp +946 -103,
src/viper/selftest_cases43.inc +1085 (new cases), selftest_cases40.inc +15 -92 and 30.inc -9 (older cases
removed or re-pointed).

READ FIRST: record 0065 items 1 and 7 in full with every "Amended" paragraph (sessions 2 and 3), items 2 to 5
(the code rows), and items 8 to 10 only for what must stay refused; records 0037 items 7 and 12 and 0028 items
2 and 3 for what they amend; the plan .claude/plans/m4-5e2-pointer-arithmetic-and-heap-arrays.md section 5.2
(the traps of Part C) and the audit paragraph of Part C in section 8; the session's reports in
/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5e2-s3/build/m4.5e2/: il-analyst-report-2.md
(C0a), -3.md (C0b, the marker experiment), -4.md (C1 and C2: what it built, what it did not, the cases removed
and re-pointed), edg-backend-report-3.md (the encoder: 510, the texts, the gate table in section 5); the earlier
audit reports internal/pending/m4.5e2/s1/auditor-report-*.md and s2/auditor-report-*.md as far as they bear on
these forms.

THIS ROUND, C-a (the values, the ordering's meaning, f__wf), an item each:
 1. vir::atom_partners and same_range_offset FIRST: with the encoder's pair test in finish_atoms they are the
    only guards against a contract that takes a range at one offset and hands it back at another (spike S52
    showed Silicon is no backstop). Can any pair with different offsets, or different counts, be matched (absent
    against a constant 0; a constant-zero offset dropped by the Builder; `owns(p[0])`, whose count is a long 1,
    against a written count; an offset on only one side; reads against owns)?
 2. The ordering as a STATEMENT (record item 7): can an annotation verify something false through it: its
    negation (`!(p < q)` must not give `q <= p`), a `?:`, a guard of an atom, an implication, an `ensures` of a
    bodiless or trusted function that states an ordering of unrelated pointers (what does a caller then learn,
    and is it sound that a caller ASSUMES "one object" from a callee's ensures it cannot check?), an ordering
    with a null operand, with the result, mixed with `==`.
 3. THE LEAK of the annotation bit (unsound if it leaks): after `check(p <= q)`, after a loop invariant, inside
    a function with a contract, a comparison IN CODE of pointers into two objects must still report
    `pointer-comparison`, and a pointer difference in code its row; also a C `assert(p < q)` (code). And the
    reverse: does any annotation position still take the code's meaning (a check inside a loop body, a check
    after a call, a nested `?:` in a check)?
 4. The value forms' obligations: the null and bound rows of `p ± i` and `&p[e]` in f__wf: under which
    hypotheses are they asserted (the clauses before them, in evaluation order); can a later clause, or the
    clause itself, be assumed first; can a requires state `q == p + 100` with no room and have the body or a
    caller verify something false; an ensures `result == p + i` of a bodiless function; what a caller's rows
    are with a derived base (`f(&a[1])`, `f(a + k)`); the invariant's obligation lines (entry and back edge);
    the check rows; the unsigned and negative integer operand and the Sub form (record item 2).
 5. The pointer difference in an annotation: the one-object row as an obligation of each position; the
    overflow row; `q - p == k` with no ordering stated; a difference with a null operand.
 6. Everything that must STILL be rejected is, at its C line, with no internal error: record item 1's table
    (a non-parameter base of the value form in a contract; a row pointer; `live` of an element; `p - k` bases;
    a measure and a function's `decreases`; a `pure` function's body and its own contract; the forms inside a
    contract's count, offset, index and a quantifier's trailing argument and inside an index in a check or an
    invariant; `old` over a new form; an integer constant folded from addresses, `check(g + 1 != NULL)`), and
    a READ through `p ± i` in a requires, ensures or invariant (refused by a new check.cpp rule in this
    snapshot; it is built later).
 7. Question 510 as built in the encoder: a global or static array plus a constant in a `check` and a loop
    invariant, in every shape (alone, first conjunct, later conjunct, an application's or a quantifier's
    argument, both modes): the folded and the written spelling get one verdict; the peeled original cannot
    smuggle a form the written spelling refuses (a nested original, a cast, a negative constant, another
    object's address); the folded type check.
 8. The encoder's item 7 sites, position by position against the record: what each refusal has behind it in
    check.cpp or the lowering now (edg-backend-report-3.md section 5), and any position where the encoder is
    still the only stop.
 9. C0's loud sites as far as this snapshot can reach them from C (it should not: the encoder refuses every
    atom with an offset; say whether any C program reaches a range atom with a non-zero offset in the
    lowering, and whether an item 10 argument form `forall(f, p + 1, n)` reaches anything but a rejection or
    the loud internal error). The self-test-only hook Builder::set_test_range_offset (vir.h/vir.cpp): can
    production code set it; should it exist.
10. The older self-test cases removed (12) and re-pointed (7), by name in il-analyst-report-4.md section 5: does
    any removal drop a refusal that should still be pinned; the report says some re-pointed cases now rest on a
    weaker, generic text.
11. That no existing program's Viper can change (the lowering's edits are gated on the new forms): read the
    edits to elem_addr, binary, lower_node and the check case for a path an OLD program takes differently.

For every item give a verdict (holds / does not hold / not determined) with the probe or the lines behind it.
Then: any wrong program that verifies (with the program); any internal error (exit 3); any rejected form that is
accepted; any `internal` row a wrong program can reach; any message that is not in source terms; what you did
not read. Mark each finding blocking, should-fix or note. Name your probe files (they stay in the lane's
build/audit-C-a/). You never edit, commit or push anything.
