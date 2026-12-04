[Read build/m4.5e2/briefings/common.md first, then build/m4.5e2/briefings/local-fallback.md, which replaces
every "on the box": by the owner's word this session's runs are on this workstation, at most 8 jobs; runs
through Silicon, the self-test and regenerations under build/m4.5e2/local-run.lock; a single file through
Silicon needs no lock.]

Your role is il-analyst, instance 16. Yours: src/vir/** and src/viper/** (lower.cpp, check.cpp, vir.*,
lowered.*, emit.cpp, selftest.cpp, selftest_cases43.inc) and build/m4.5e2/il/c3-mutations.md. Never yours:
src/backend, tests/, scripts/. You are the only holder of your files.

You continue from build/m4.5e2/il-analyst-state.md; read it first (the last PROVED snapshot and the next free
name; what instances 14 and 15 built of C4), then build/m4.5e2/il-analyst-report-15.md and
build/m4.5e2/auditor-report-C-b.md IN FULL (audit round C-b on refs/tmp/e2-j41 = e2-il69's tree with the gate
open; its probe sources and text mutants are in build/m4.5e2/audit-C-b/{p,r,s,x,mut}/). The local baseline for
condition (d) is /home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5e2-s3-local/build/e2s3-base/vir
(read-only). NOTE: src/backend/encode.cpp in the worktree may change once while you work (edg-backend puts its
finished file there in one cp); it is not yours and your self-test does not depend on it.

YOUR TASK: THE LOWERING'S AND THE CHECKER'S FIXES OF AUDIT ROUND C-b, in this order (if your state file says
C4 is not complete, the orchestrator's message says which comes first):
 1. F1, BLOCKING (exit 3 on programs the record accepts): `block_call_rows`, `block_entry_checks` and
    `block_returns` loop `o` over EVERY atom of the contract and call `site_root(o, false /* GUARD ... */)`;
    `o` can be a range or element atom at a non-zero offset on ANOTHER parameter beside a block site
    (`owns_block` on a parameter or the result, an owning result). The rows compare liveness cells only,
    which name the block, so the offset is not read and passing `true` is right (the auditor's reading:
    CHECK it yourself in each of the three rows, and say what each row compares). Cases e2cb_block_* from
    the auditor's probes x19, x20, x22, x25, b07, b11 (positives that verify; say what each printed before)
    and the zero-offset twins; a must-fail twin per site where the row is the one that reports (a block
    passed that is the range's object; a callee that frees the block and still promises it). Correct the
    comments, and re-read EVERY OTHER site that instances 10 to 12 settled as a guard "by reading" for the
    same mistake (the comment names one variable, the loop runs over another): list each with one line.
 2. F2: FIVE SILICON CASES that pin mutations M6, M7 (wf_method's ties #3 and #2), R3 (the quantifier-ghost
    tie's Sub slot), R4 and R5 (the element read's key: old and post, the sign class). The auditor's C
    programs: audit-C-b/p/c3_m6.c (w_m6: L5 overflow), c3_m7.c, c3_r3.c, c3_r5.c (w_r5 at L4, w_r4 at L13),
    each a WRONG contract that must be reported and that a dropped offset or a merged key would verify (its
    text mutants in audit-C-b/mut/ show which line changes). Write each as a self-test case (the wrong
    function fails with ONE `overflow`; the positive twin verifies), then RUN THE MUTANT BUILDS M6, M7, R3,
    R4, R5 against them: each must now FAIL ITS NAMED CASE IN SILICON. Update the table's rows to "Silicon".
    The reason given so far ("f__wf asserts nothing that consumes it") was wrong; correct it in the table.
 3. F3: CERASTES_SELFTEST_SKIP_TEXT set non-empty skips every text check and the summary still prints "0
    problems". Make the summary say that the text checks were SKIPPED and make the self-test's exit status
    non-zero whenever the variable is set (a mutation runner reads the output, not the status: adjust
    build/m4.5e2/il/*/mut.py only if one of them tests the status), so that no check run can pass with it.
 4. (THIS ITEM DECIDES A RECORD QUESTION: answer it exactly.) check.cpp's BACKSTOP for W1. The front end does
    NOT fold operators over constants in an attribute's argument, so `p + (0 - 1)`, `&p[0 - 1]`,
    `owns(p[0 - 1])` reach VIR as Sub(Const 0, Const 1) and the encoder (which may only read a constant, a
    signed or a converted constant) lets them through; the function then has an unsatisfiable requires. If
    VIR ALREADY HAS a constant evaluator you can call (name it and where it is used today), refuse in
    check.cpp a range atom's offset whose value is a negative constant, at its C line, with rejection cases
    for the three spellings and positives for `p + (2 - 1)` and `p + (N - 1)` (they must stay accepted). If
    VIR has none, DO NOT WRITE ONE: say so in the first line of your report; the record is then amended to
    hold an operator expression over constants like a symbolic k. The briefing's older text of this item
    follows:
    check.cpp's BACKSTOP for W1: the encoder is being fixed to refuse a constant negative offset by its
    VALUE (`p + (0 - 1)`); check.cpp (about L2084) tests a `Const` only. If VIR has a constant evaluator you
    can call (say which), refuse a constant-valued negative offset of a range atom there too, with a
    rejection case for `Sub(Const 0, Const 1)`; if it has none, do not write one: say so.
 5. MESSAGE WORDING (invariant 7; record item 9: "the place spelled as written in every message"): (a) an
    element atom written `owns(*(p + i))` is spelled `p[i]` in messages: spell it as written, `*(p + i)`
    (the encoder's atom text is `owns(*(p + i))`: take the place from it); (b) "every element of `p[i]`" for
    an element atom in the must_init postcondition's message and in the `uninitialized` row at a call: for
    an element atom say "`p[i]`" without "every element of"; (c) that `uninitialized` row at a call names
    the CALLEE's `p[i]` instead of the caller's place (`a[1]`): substitute the argument as the permission
    row's message does. Message needles for each; the zero form's texts unchanged ((d) decides).
 6. Extend build/m4.5e2/il/c3-mutations.md (the F1 sites' rows; the five rows now "Silicon"). The rows the
    auditor judged "changes a verdict but never to verified" (X7, shown; X3a, X3b-1, X3b-2, X-flags, X-type,
    X-lens-member, M4, G2b, L-in-range: not run) and "no verdict can become wrong" (GR, L-entry-split) get
    the auditor's reason in place of the instance's.
 7. Two cases instance 15 did not write (C4; tests only): the quantifier's own `out-of-bounds` row at its
    argument (`forall(f, a + 5, n)` over `int a[4]`: ONE error at the argument), and a quantifier over a
    global array plus a constant in a `check` (`check(forall(nonneg, g + 1, 3))`: verifies; its twin fails):
    question 510's form for the quantifier, which `forall_loop_base` accepts but no case has run.
THE ZERO FORM'S TEXT DOES NOT CHANGE BY ONE BYTE: (d) over the baseline's 3,738 cases, with a command whose
errors are visible. Snapshots from the state file's next free name, five conditions RUN locally each time;
snapshot after items 1 and 2. Hand back at a proved snapshot when done or when your context passes about 35
minutes, with the state file exact.
Report 16 (build/m4.5e2/il-analyst-report-16.md): the snapshot rows with the five conditions' outputs; each
fix with the lines changed, its cases and what ran; item 1's re-read list; the mutation table's counts by
state; every run with its command, as "local"; questions (fail closed or unsound first); your token count.
