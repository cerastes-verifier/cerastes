You audit one small diff of cerastes, a C/C++ verifier (EDG front end -> VIR -> Viper/Silicon -> Z3), read-only.
A wrong program reported as "verified" is the worst outcome; say plainly what you ran and what you only read.

THIS IS THE SECOND RE-READ OF ONE RULE, WITH A MECHANICAL CRITERION. Read first, in
/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5e2-s3/build/m4.5e2/: auditor-report-C-d.md (the
first re-read on refs/tmp/e2-j43: X1 not closed: findings F1 and F2; its probes: build/m4.5e2/audit-C-d/x/)
and il-analyst-report-18.md. After two findings in one rule the plan's default was taken (question 543):
THE CONSTRUCT IS REJECTED. Record 0065 item 10 (the session worktree's
internal/decisions/0065-pointer-arithmetic-and-heap-arrays.md, the paragraph "Amended before the code
(session 3, 2026-12-04; question 543 ...)"): a `pure` application whose pointer argument is at an offset is
rejected at the application's C line when the callee's contract holds a quantified clause, whatever the
clause reads; a callee without one is applied at an offset as before; a bare argument takes the paths it
took (the internal error of such a callee applied to a bare argument in a `check`, your note N1, is older
than this milestone and is NOT to change).

THE SNAPSHOT is refs/tmp/e2-j44 (174741ea); source in /home/mborland/Documents/cerastes/cerastes/.claude/worktrees/
m4.5e2-audit; THE DIFF is `git diff refs/tmp/e2-j43 refs/tmp/e2-j44 -- src/` (check.cpp and lower.cpp: 74
insertions, 78 deletions; self-test cases). The built binary of this tree is the session worktree's:
  cd /home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5e2-s3 && . build/env.sh && \
  export TMPDIR=/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5e2-s3/build/m4.5e2/tmp && \
  build/cerastes verify <file> --std=c23|c++20
(check that `diff -rq` of that worktree's src against the audit worktree's src is empty and that the binary
is not older than src/vir/check.cpp; do not build). Keep ALL your probe files under that worktree's
build/m4.5e2/audit-C-e/ (it exists); write nowhere else; at most 4 probes in parallel (a test run and a proof
are running on this machine: no time is a finding).

THE CRITERION, mechanically:
 1. EVERY application of a `pure` function whose contract holds a `cerastes_forall` (in its requires, in its
    ensures, under `||`, in a `?:` arm, in a second requires clause) to a pointer argument at an offset
    (`p + c`, `&p[c]`, `a + c`, `&a[c]`, `c + p`, `p + 0`, a global or `static` array plus a constant; one
    argument of several at an offset; the same pointer twice) in EVERY position (a requires, an ensures, a
    `check`, a loop invariant, a do-once invariant, under a written quantifier, as an argument of another
    application) EXITS 2 WITH ONE ERROR AT THE APPLICATION'S LINE, in both modes; no exit 3, no verdict.
    Rerun ALL of round C-d's x-probes and round C-c's b5-probes on this binary and give one table:
    file, mode, exit status before (your C-d results) and now. Every probe that exited 3 in C-d for F1 or
    F2 must exit 2 now. Then look for an application of such a callee at an offset that is NOT rejected
    (the rule tests "the argument is a pointer-typed element address and a `Forall` occurs in the callee's
    requires or ensures": an argument that is an offset pointer in another VIR shape: a conditional
    `c ? p + 1 : p`, a cast, a parenthesised or comma form, a pointer VARIABLE that the encoder inlines;
    a quantified clause the callee reaches only through ANOTHER `pure` function it applies in its own
    contract or body; a `cerastes::forall` spelling in C++).
 2. A callee WITHOUT a quantified clause applied at an offset is unchanged: your C-c b1 to b4 positives and
    twins as far as they have no quantified callee; round C-d's x08, x09, x10, x13: same outcomes as in C-d.
 3. BARE arguments are unchanged: N1's b5c, x07n, x07x print byte for byte what they printed on e2-j43
    (compare with your C-d outputs); b5e and the bare forms of x15 and x07 (x15a_bare to x15d_bare, x15i,
    x07o to x07v) have their C-d outcomes; the WORKAROUNDS verify (`q == p + 1 && g(q, n)` in a contract; a
    pointer variable in a check) and their wrong twins fail.
 4. The diff holds nothing else: read every hunk (the walk `clause_unindexed_read` removed; the shared
    predicate kept for `forall_shape`; the loud guard at the top of `apply_site_forall`; two reworded
    texts of the constants-only offset rule: "in C++ an enumerator cannot be used in an offset" and the
    element atom's wording): is `apply_site_forall` the ONLY place the lowering instantiates a callee's
    quantified clause at an application (grep for the other readers of a callee's requires at an
    application: apply_conjuncts, apply_frame, apply_check, apply_inv, wf_method), and can any existing
    program (one the base accepted) meet the new refusal?
For every item: holds / does not hold / not determined, with the probe or the lines. Findings marked blocking,
should-fix or note; a wrong program that verifies or an exit 3 that is not N1's FIRST. You never edit, commit
or push. Return the complete report as your final message; the orchestrator saves it.
