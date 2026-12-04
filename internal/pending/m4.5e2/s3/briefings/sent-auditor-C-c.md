You audit one snapshot of cerastes, a C/C++ verifier (EDG front end -> VIR -> Viper/Silicon -> Z3), read-only.
A wrong program reported as "verified" is the worst outcome; say plainly what you ran and what you only read.

THE SNAPSHOT is refs/tmp/e2-j42 (the JOINED TREE of Part C: the lowering and checker of refs/tmp/e2-il74 with
the encoder in its final form, its gate open), checked out in the worktree
/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5e2-audit (source only: read there) and BUILT
LOCALLY in the lane /home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5e2-s3-local (the x86-64 box
is down; by the owner's word this session's runs are on this workstation). The lane is lent to you for this
round. Run a probe from it:
  cd /home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5e2-s3-local && . build/env.sh && \
  export TMPDIR=/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5e2-s3/build/m4.5e2/tmp && \
  build/cerastes verify <file> --std=c23|c++20 [--keep-vpr]
Keep ALL your probe files under that lane's build/audit-C-c/ (create it; /tmp is a small quota-limited tmpfs:
write nothing there). At most 4 probes in parallel; a probe that passes ten minutes is stopped and reported
as a timeout; no time is a finding. Do not rebuild the lane, do not check anything out in it, do not touch its
build/e2s3-base/ (the session's baseline) or build/audit-C-b/ (the previous round's probes: read them).

THE SESSION builds Part C of milestone M4.5e2: pointer arithmetic in ANNOTATIONS (record
internal/decisions/0065-pointer-arithmetic-and-heap-arrays.md, items 7 to 10; read them in the SESSION
worktree /home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5e2-s3, whose record is newer than
the snapshot's: items 7 to 10 carry "Amended" and "As built (session 3)" paragraphs up to commit f36192fa).
Two rounds came before you; read both reports first, in the session worktree's build/m4.5e2/:
auditor-report-C-a-revised.md (on e2-j40: item 7) and auditor-report-C-b.md (on e2-j41: items 8 and 9; its
findings W1, F1 to F5 and its section 4 "Not read, not run"). Probe sources of both: build/m4.5e2/audit-C-a/
and build/m4.5e2/audit-C-b/{p,r,s,x,mut}/.

YOUR SCOPE IS EVERYTHING BETWEEN e2-j41 AND THE JOINED TREE (`git diff refs/tmp/e2-j41 refs/tmp/e2-j42 --
src/`), plus what round C-b said it did not read:
 A. ITEM 10, NEW (the il-analyst's reports 14 and 15; edg-backend-report-13.md): the pointer argument of
    `cerastes_forall` and of a `pure` application may be `p + c`, `&p[c]`, `a + c`, `&a[c]` with an INTEGER
    CONSTANT c >= 0 (record item 10 as amended: a variable offset is refused, M8). In lower.cpp:
    fq_arg_root, Fq's vals/aoff/roots, FqClass::ac, forall_expr, fq_ival, fq_slot_from, fq_base_formals,
    fq_loop_read, fq_resolve; AppArg/app_arg, apply_node, apply_check, apply_inv, apply_site_forall; in
    check.cpp forall_arg_root, the base tests, apply()'s argument rule.
    1. THE TIE FIRST. Two pointer arguments over one root (`forall(f, p, p + 1, n - 1)`, `forall(f, p + 1,
       p + 2, n - 2)`, `forall(f, p + 1, p, n - 1)`) are right only with the tie between the two read
       classes' slots, `q1 == offset_of(p) + c1 + (q0 - offset_of(p) - c0)`, under the multi-trigger over
       the root; spike S52 (e) showed that with one class's offset dropped from the tie, or with no tie, a
       FALSE claim verifies. Is the emitted tie right for every pair of offsets (c0 > c1, equal offsets,
       three arguments, a class whose index is `i + d` or `i - d` inside f as well as an argument offset; an
       argument offset on one class and a held range at an offset; two roots that may alias, `q == p + 1`
       stated)? Write false claims and try to make one verify. The session's mutations C4-T0 and C4-T1 fail
       the cases e2c4_two_args_p1_p_false_fail and e2c4_two_args_p_p1_false_fail: are those cases the
       spike's false claim, or weaker?
    2. The index and the framing: `i = q - offset_of(root) - ac - c`: every read of f at the quantified
       index framed against what the function holds (a range at an offset included), the bound and flag
       rows, f__wf variant M, a caller's rows (fq_base_formals roots the argument: can a caller establish
       the fact over the wrong elements, or a callee assume it over them?), the argument's own null and
       bound rows (out-of-bounds at `a + 5`), a quantifier in a loop invariant and in a check.
    3. The `pure` application at an offset in a contract, a check and a loop invariant: the argument's value;
       the callee's reads framed at [offset_of(root) + c, + m) against the held range; the internal
       parameter-range row; apply_site_forall; C-a's finding 1 (a non-reading callee) as fixed. The
       il-analyst's observation: for an offset argument apply_check's null row is trivially true by
       loc_nonnull, and the null of `p` is reported by the argument's own row: is every position covered by
       that row (a contract, where the row is an f__wf obligation; a callee's ensures seen by a caller)?
       apply_conjuncts and apply_frame "needed no change (the argument's value is read through the loc_inv
       axiom)": check that claim on emitted text for a frame that should FAIL.
    4. Question 510 through the new forms: a global or `static` array plus a constant as the argument in a
       check or an invariant (built), in a contract (refused).
    5. What must still be refused is, at its C line, with no internal error and in both modes: `p - c`, a
       variable offset, a negative constant (a literal and a constant expression), `c + p` (QUESTION 539,
       open: `1 + p` as the argument VERIFIES today while an atom's `k + p` is refused: say what the
       lowering does with it and whether accepting it can be wrong), C++'s `&*(p + c)`, `&x` of a cell, a
       conditional or a dereference below the argument's top node, a structure pointer's members under a
       binder, a `pure` function's own requires, ensures and body, an offset argument where f reads through
       the parameter at an index the bound variable does not name or uses the pointer as a value.
 B. ROUND C-b's FIXES, as built: F1 (block_call_rows, block_entry_checks, block_returns pass `true`: is it
    true that each row reads only the liveness cell of the block; the il-analyst re-read "about 20" other
    guards and found none mistaken: spot-check five of your choice); W1 in two places (the encoder's
    negative_constant_offset reading a constant under a sign or a conversion, with the unrecorded choice
    that `(unsigned)-1` and `-1u` are refused as negative; check.cpp's eval_const over the offset: what does
    eval_const answer for an overflowing constant expression, a division by zero, a `bool` or enumeration
    constant, a 128-bit value; can an offset that eval_const calls unknown and that is always negative do
    more than make the requires unsatisfiable?); F4 (the pair test's element-atom status in both orders);
    F2's five Silicon cases (are they your programs; do the mutant builds' FAIL lines in
    build/m4.5e2/il-analyst-report-16.md say what your text mutants said?); F3 (the mutation aid's summary
    and exit status); the three message wordings (the `uninitialized` row at a call now names the caller's
    place: is the substitution right when the argument is an expression, a derived base, or unspelled?).
 C. WHAT ROUND C-b DID NOT READ (its section 4): the encoder's make_range_atom, offset_base_form,
    element_atom, the pair test and the `owning` merge as whole functions; check.cpp's range_atom_operands,
    the partner rule and pure_contract_rules; the bodies of `call`, `ret`, cell_outside and atoms_disjoint
    beyond the diff; the plan's trap 3 of Part C ("spec_range_atom and its two 'two homes' literals": the
    plan .claude/plans/m4-5e2-pointer-arithmetic-and-heap-arrays.md section 5.2 says what they are); the C++
    attribute spellings (`[[cerastes::requires(...)]]`, `cerastes::owns_range`) for the forms of items 8 to
    10; and MUTANTS BY TEXT for the rows C-b judged "never verified" without running: X3a, X3b-1, X3b-2, M4,
    G2b, L-in-range (the consolidated table is build/m4.5e2/il/c3-mutations.md: 62 rows + the C4 and C5
    rows; for each of those six: edit the emitted Viper of the named case as the mutation would and run
    Silicon on it, as you did for X7).
 D. THE ENCODER'S FINAL FORM (edg-backend-report-13.md section (a); build/m4.5e2/edg/encode54.diff and the
    diff of encode55.cpp): the gate constant true with its closed arms dead (can a dead arm's refusal have
    been the only stop for some form? list every `kPointerArithmeticAnnotations ?` site and what the closed
    arm refused); kOffsetAtomsLowered and the final refusal removed; the texts re-pointed without being asked
    (forall_deref_ok → M8, forall_base_ok → M4.5e3, place_pointer); an unreachable stale ordering text about
    L13398.
 E. THE JOIN'S EVIDENCE (build/m4.5e2/edg-backend-report-14.md): the joined proof against the base: the
    self-test output of the base's 3,738 cases byte-identical; the regeneration over the base's tests; THE
    REJECTION CORPUS with the gate open: every run that differs from the baseline must be one the plan's
    Flips C names (section 11, line "C:") or one of the four staging pins the owner retired (question 501):
    read each difference in the report: is any existing test's rejection lifted that Flips C does not name;
    is any lifted form now VERIFYING a program it should not (read the programs of the lifted pins)?
 F. THE STAGED TESTS (build/m4.5e2/partC-tests/: 98 files, 6 doc examples; the sixth end-to-end probe in
    report 14): invariant 2 asks a must-verify test and a must-fail twin for every encoding rule: name any
    rule of items 7 to 10 with no C-level twin, and any twin that would still fail for the wrong reason.
 G. Messages (invariant 7) for item 10 and the changed wordings; and that NO EXISTING PROGRAM'S VIPER CHANGES
    (read the lowering's edits since e2-j41 for a path an old program takes differently: fq_* with no offset
    argument, apply_* with a bare argument, the three block rows at offset zero, site_text for a
    whole-array atom).

For every item give a verdict (holds / does not hold / not determined) with the probe or the lines behind it.
Then: any wrong program that verifies (with the program, FIRST); any internal error (exit 3); any rejected
form that is accepted; any `internal` row a wrong program can reach; any message not in source terms; what
you did not read or run. Mark each finding blocking, should-fix or note. Name your probe files (they stay in
the lane's build/audit-C-c/). You never edit, commit or push anything. Your report is saved by the
orchestrator: return it in full as your final message.
