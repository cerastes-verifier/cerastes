[Read build/m4.5e2/briefings/common.md first, then build/m4.5e2/briefings/local-fallback.md, which replaces
every "on the box": by the owner's word this session's runs are on this workstation, at most 8 jobs, one heavy
run at a time under build/m4.5e2/local-run.lock.]

Your role is il-analyst, instance 11. Yours: src/vir/** and src/viper/** (lower.cpp, check.cpp, vir.*,
lowered.*, emit.cpp, selftest.cpp, selftest_cases43.inc). Never yours: src/backend, tests/, scripts/. You are
the only holder of your files.

You continue from build/m4.5e2/il-analyst-state.md; read it first (it names the last PROVED snapshot of C3 Step
B2, callers of a function whose contract holds a range atom at an offset, completed by instance 10: which tags
are BUILT, which are GUARDS, which are left, and the next free name), then
build/m4.5e2/il-analyst-report-10.md (what instance 10 settled and left; the mutation table
build/m4.5e2/il/c3-mutations.md), -report-9.md and build/m4.5e2/il-analyst-report-3.md section 5 (the consumer
table). Read record 0065 item 8 with its amendment paragraphs (the record's last commit is c99197b3), record
0060 item 11 IN FULL (loops over a parameter's range: the range place, its rows, the cell place's "not inside
r" guard, the entry case splits, reads in invariants framed by the interval test, two read places in the sum
form) and item 12 (markers), and record 0062's items on a pure application's framing as far as they name a
range atom. The local baseline for condition (d) is /home/mborland/Documents/cerastes/cerastes/.claude/
worktrees/m4.5e2-s3-local/build/e2s3-base/vir (read-only for you).

YOUR TASK IS C3 STEP B3: EVERYTHING ELSE THAT READS A RANGE ATOM AT AN OFFSET, so that after it NO `C3-PENDING`
tag is left but the quantifier's and the application's offset ARGUMENT (C4, the next instance):
 0. NOT yours: instance 10's Group 2 (X3b's case, the structure access beside a call, the kept-fraction
    attempt, G2's second branch): the instance AFTER you takes it with the pure-application framers. Your
    order is items 1, 5, 2; then 3 and 4 only if your context allows (hand back at a proved snapshot at about
    35 minutes: a hand-back after items 1, 5 and 2 is the expected outcome). One small repair first: the
    mutation aid CERASTES_SELFTEST_SKIP_TEXT skips the text checks when it is set but EMPTY (instance 10's
    needle run could not run): an empty value must mean "not set".
 1. LOOPS in a function whose requires holds a range atom at an offset: range_places (the place's bounds at
    their entry values: lo = offset_of(p) + k, hi = lo + n; the amount; the guard), the marked entry and
    back-edge rows, the conjuncts (permissions, flags kept, type range, values kept), the cell place's "not
    inside r" guard, the entry case splits, the interval frame of a read in an invariant or measure
    (inv_interval_frame, inv_range_chain, inv_framing_any, range_place_hit, rp_slot, range_row_amount,
    range_marked_rows), two read places in the sum form. Cases e2c3b3_loop_*: a fill loop and a search loop
    over owns_range(p + k, n) and reads_range(p + 1, n) with `p[k + i]` in the body and in the invariant
    (verify); twins: the loop writing p[k - 1] (ONE error), an invariant reading below the place
    (`permission`: "this loop invariant reads ..., which this loop does not hold"), the entry rows failing when
    a callee kept an element of the offset range, a cell parameter just below the range written in the loop
    (verifies) and inside it (the guard).
 2. MARKERS (ref_to_uninit, must_init) on a parameter whose range atom is at an offset: lift check.cpp's C0
    refusal and build the rows that follow the bounds (record 0060 item 12: no flags required on entry over
    the offset interval; the must_init return row over it). If a marker's rows turn out to need more than the
    bounds (say exactly what), keep the refusal, name the text's home (M8) and report: the orchestrator amends
    the record before the commit.
 3. THE PURE-APPLICATION FRAMERS (pf_atom_quants, apply_frame, apply_conjuncts, apply_inv, apply_check,
    wf_method #4, wf_keep_facts #1 and #2). They frame an application `g(q, ...)` of a `pure` function whose
    own requires holds `reads_range(a, m)` (always at offset zero: a pure function's own range atom at an
    offset is refused, M4.5f1, record item 1) against what the APPLYING function holds. The applying function
    may now hold its range at an offset (`requires(reads_range(p + k, n))`), so each framer must compare by
    absolute slots: the callee's interval [offset_of(arg), offset_of(arg) + m) against the holder's
    [offset_of(p) + k, offset_of(p) + k + n). In THIS step the application's argument is a bare parameter or
    pointer variable (the offset ARGUMENT `g(p + k, ...)` is C4's, the next instance). Cases e2c3b3_apply_*, in
    a contract, a check and a loop invariant: a positive `requires(reads_range(p + 1, n) && q == p + 1 &&
    g(q, n) ...)` with a second pointer parameter q placed by item 7's value form (the frame holds because
    q's interval is the held one), and the twin `g(p, n)` under the same held range (the application reads
    p[0], which the function does not hold: ONE `permission`, the framing row's message). If a framer cannot
    be reached with a non-zero held offset by any program, say why and keep its loud guard with its case.
 4. The self-test-only hook Builder::set_test_range_offset and its corpus-reuse cases: when the last loud site
    that needed them is built, REMOVE the hook and those cases (audit round C-a, finding 9: a public hook on
    the production Builder must not be in the committed tree). If a loud site still needs a corpus-reuse case
    (a GUARD of instance 10 shown through the hook), say which and leave the hook for the next instance, with
    a proposal for showing each such guard without it.
 5. THE PLACE'S SPELLING IN A MESSAGE (record 0065 item 9: "the place spelled as written in every message";
    invariant 7). The third end-to-end probe shows the call's message ignoring the offset: with
    `set1(int *p, int n, int v) requires(owns_range(p + 1, n))` the call `set1(q, 3, 7)` prints "calls `set1`,
    which needs to own `q[0..3)`, without owning it" (the elements are q[1..4)), and with `set_at(int *p, int
    i, int v) requires(owns(p[i]))` the call `set_at(q, n, 5)` prints "... needs to own `q[0..1)` ..." (the
    element is q[n]). Build the spelling with the offset in every message that spells a range's place (the
    call rows, "returns without owning ...", "the contract of f reads ... without owning it", the must_init
    return row, the loop's rows; the helpers near "`p[0..n)`: the pointer and the count as the user wrote
    them" in lower.cpp): two numbers give `q[1..4)`; otherwise the offset and the count as written,
    `q[k..k + n)`; an element atom `owns(p[i])` is spelled as the element, `q[n]` (the argument's text
    substituted as the count's is today); the zero form's text unchanged; nothing printed that the user did
    not write (the helpers' existing rule: empty when a part has no spelling). Message needles in the cases of
    the call rows (e2c3b2_*) and of yours pin it; list every message text that changed.
Each consumer built loses its C0 loud case by name and gets ONE dropped-offset mutation that fails a named
case IN SILICON (CERASTES_SELFTEST_SKIP_TEXT lets a mutant through to Silicon); extend
build/m4.5e2/il/c3-mutations.md. THE ZERO FORM'S TEXT DOES NOT CHANGE BY ONE BYTE ((d) over the baseline's
3,738 cases, with a command whose errors are visible). `grep -c C3-PENDING src/vir/lower.cpp` and the list of
what is left go into the report.
Snapshots from the state file's next free name, five conditions RUN locally each time; snapshot after item 1,
then continue. Hand back at a proved snapshot when your context passes about 35 minutes, with the state file
exact. NOT yours: the quantifier's and the application's offset argument and the tie (C4).
Report 11 (build/m4.5e2/il-analyst-report-11.md): snapshot rows with the five conditions; cases by name;
consumers built and still loud; the mutation table; every run with its command, as "local"; questions (fail
closed or unsound first); your token count.
