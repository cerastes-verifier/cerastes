[Read build/m4.5e2/briefings/common.md first, then build/m4.5e2/briefings/local-fallback.md, which replaces
every "on the box": by the owner's word this session's runs are on this workstation, at most 8 jobs; runs
through Silicon, the self-test and regenerations under build/m4.5e2/local-run.lock; a single file through
Silicon needs no lock.]

Your role is il-analyst, instance 19. Yours: src/vir/** and src/viper/** (lower.cpp, check.cpp, vir.*,
lowered.*, emit.cpp, selftest.cpp, selftest_cases43.inc) and build/m4.5e2/il/c3-mutations.md. Never yours:
src/backend, tests/, scripts/.

You continue from build/m4.5e2/il-analyst-state.md; read it first (last PROVED snapshot refs/tmp/e2-il76; the
worktree's src/vir and src/viper equal it; next free name e2-il77), then build/m4.5e2/il-analyst-report-18.md
(question 543's rule as instance 18 built it) and build/m4.5e2/auditor-report-C-e.md IN FULL (the second
re-read on refs/tmp/e2-j44: the rule closes every internal error; finding S1: IT ALSO REJECTS A PROGRAM THE BASE
VERIFIED; its probes are in build/m4.5e2/audit-C-e/d/ and h/). Record 0065 item 10 is ALREADY amended (the
last commit of internal/decisions/0065-...: read the paragraph "Amended before the code (session 3,
2026-12-04; the second re-read, round C-e, finding S1)").

YOUR TASK, ONE SMALL CHANGE AND ITS PROOF:
 1. THE RULE BECOMES EXACTLY "WHAT THE BASE DID NOT ACCEPT". Today check.cpp's apply() (about L6483 to L6489)
    rejects the application when ANY argument is a pointer-typed element address and the callee's contract
    holds a `Forall`. A matrix ROW (`m[1]`, `m[0]`, `c[1][0]` of a three-dimensional local, a global matrix's
    row) passed for a pointer parameter that NEITHER an atom NOR a quantified clause of the callee names is
    such a node, and the tree before this milestone VERIFIED that program (the auditor's d03, d05, d09, d12,
    d13; d10 is the wrong twin that must fail; d11 the control with a callee without a quantified clause).
    The rule must fire when, and only when, the callee's contract holds a `Forall` AND
      (i) the argument for a parameter that an atom or a quantified clause of the callee NAMES (the set the
          existing code calls `named`: read how apply() computes it and say so) is an element address of any
          kind (the base's apply() refused that; read the base: `git show aeffe16c:src/vir/check.cpp`), OR
      (ii) the argument for any OTHER pointer parameter is one of Part C's value forms: `p + c`, `&p[c]`,
          `a + c`, `&a[c]`, `c + p` over a pointer or an array of scalars (say exactly how you tell these
          from a row on the VIR: the element address's FORM and what its element is; the base's ENCODER
          refused them, so the base never saw them here).
    A ROW of a matrix for a parameter the callee does not name is NOT rejected and takes the base's path.
    The message: when the argument is a row it is never printed (the row is accepted); otherwise unchanged.
 2. THE LOWERING'S GUARD at the top of apply_site_forall: THE SAME CONDITION (one predicate shared by the
    checker and the guard if they can share a header; otherwise the same test written twice with a comment
    in each naming the other): an unnamed row passes the guard and is lowered as at the base. Show that the
    lowering of d03 is the base's: its emitted Viper for the same VIR is what e2-il74's lowering wrote for
    an unnamed row (a self-test case, compared by its text), and that the clause's read classes never take
    the unnamed argument.
 3. The stale comment at lower.cpp about L11831 (it names `clause_unindexed_read`, which no longer exists).
 4. A SELF-TEST CASE THAT PINS THE GUARD ITSELF (the auditor's note N-b: none exists; the kit has one for
    another backstop, e2c3b1_row_at_offset_backstop: do the same): VIR that the checker would refuse, built
    past the checker the way that case does, reaching the guard's internal error with its text.
 5. Cases: positives: an unnamed ROW argument of a quantified callee in a check and in a loop invariant
    (d03's and d05's shapes) verifying, with d10's wrong twin failing; rejection cases: (i) an element
    address for a NAMED parameter (the existing e2c4b_rej_quant_callee_* stay), (ii) `p + 1` and `&a[1]` for
    an UNNAMED parameter of a quantified callee (the auditor's h24a, h24c: rejected today, rejected after).
    MUTATIONS: condition (ii) removed (an unnamed `p + 1` then passes the checker): the named case fails by
    reaching the guard; the row exemption removed: the positive row cases fail (rejected).
 6. C PROBES through the session worktree's build/cerastes after your change (single files, both modes; the
    auditor's sources, copied to your own scratch directory under build/m4.5e2/il/c7/): d03, d05, d09, d12,
    d13 VERIFY; d10 fails as at the base; d11 unchanged; and a sample of TWENTY of round C-e's class Q files
    (build/m4.5e2/audit-C-e/table-xb.txt lists them: take b5a, b5b, b5d, b5f, x15a_contract, x15a_inv, x07a,
    x07w, x02a, x05a, x05m, x05r, x05s, x05t, x03a, x08a, x10a, x13a, h24a, h24c): each still exit 2 with
    one error at the application's line; b5e and the workarounds w1, w2 verify; N1's b5c byte for byte.
THE ZERO FORM'S TEXT DOES NOT CHANGE BY ONE BYTE: (d) over the baseline's 3,738 cases, with a command whose
errors are visible. ONE snapshot (e2-il77), five conditions RUN locally. Hand back when done.
Report 19 (build/m4.5e2/il-analyst-report-19.md): the rule as code (quote the condition); how `named` is
computed; how a row is told from Part C's forms; the five conditions' outputs; item 6's table; every run with
its command, as "local"; your token count.
