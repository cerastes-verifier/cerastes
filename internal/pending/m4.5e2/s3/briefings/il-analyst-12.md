[Read build/m4.5e2/briefings/common.md first, then build/m4.5e2/briefings/local-fallback.md, which replaces
every "on the box": by the owner's word this session's runs are on this workstation, at most 8 jobs; runs
through Silicon, the self-test and regenerations under build/m4.5e2/local-run.lock; a single file through
Silicon needs no lock.]

Your role is il-analyst, instance 12. Yours: src/vir/** and src/viper/** (lower.cpp, check.cpp, vir.*,
lowered.*, emit.cpp, selftest.cpp, selftest_cases43.inc) and the mutation table build/m4.5e2/il/c3-mutations.md.
Never yours: src/backend, tests/, scripts/. You are the only holder of your files.

You continue from build/m4.5e2/il-analyst-state.md; read it first (last PROVED snapshot refs/tmp/e2-il68: C3
with callers, the return side, loops, markers and the place's spelling built; the worktree's src/vir and
src/viper equal it; next free name e2-il69), then build/m4.5e2/il-analyst-report-11.md, -report-10.md (its
section 6: the plan for "group 2") and -report-9.md section 5, and build/m4.5e2/il/c3-mutations.md. Read
record 0065 item 8 with its amendment paragraphs (the record's last commit is c99197b3) and record 0062's
items on a pure application's framing as far as they name a range atom (the callee's `reads_range`, the
applying function's held ranges, the framing row and its message). The local baseline for condition (d) is
/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5e2-s3-local/build/e2s3-base/vir (read-only).

YOUR TASK FINISHES C3: after it `grep -c C3-PENDING src/vir/lower.cpp` counts ONLY what is the quantifier's
and the application's offset ARGUMENT (C4, the next instance: `g(p + k, ...)`, `forall(f, p + 1, ...)`; not
yours). In this order, a snapshot with the five conditions after items 1+2 and again at the end:
 1. THE PURE-APPLICATION FRAMERS: pf_atom_quants (x3 tags), apply_frame, wf_keep_facts, wf_method #4 (and
    apply_conjuncts, apply_inv, apply_check as far as they read a held range). They frame an application
    `g(q, ...)` of a `pure` function whose own requires holds `reads_range(a, m)` (always at offset zero: a
    pure function's own range atom at an offset is refused, M4.5f1, record item 1) against what the APPLYING
    function holds. The applying function may now hold its range at an offset (`requires(reads_range(p + k,
    n))`), so each framer compares by absolute slots: the callee's interval [offset_of(arg), offset_of(arg) +
    m) against the holder's [offset_of(p) + k, offset_of(p) + k + n). In THIS step the application's argument
    is a bare parameter or pointer variable. Cases e2c3b4_apply_*, in a contract, a check and a loop
    invariant: a positive `requires(reads_range(p + 1, n) && q == p + 1 && g(q, n) ...)` with a second pointer
    parameter q placed by item 7's value form (the frame holds because q's interval is the held one), and the
    twin `g(p, n)` under the same held range (the application reads p[0], which the function does not hold:
    ONE `permission`, the framing row's message, with the place spelled by instance 11's rule). Each built
    framer: ONE dropped-offset mutation that FAILS A NAMED CASE IN SILICON. A framer that no program reaches
    with a non-zero held offset is a GUARD: say why, keep it loud, name the predicate in the comment.
 2. THE HOOK: when the last loud site that needs a corpus-reuse case is built, REMOVE
    Builder::set_test_range_offset from vir.h/vir.cpp and its cases (audit round C-a, finding 9: a public hook
    on the production Builder must not be in the committed tree). If a GUARD still needs the hook to be shown,
    say which and propose how to show it without the hook; do not keep the hook for it.
 3. THE MARKER RERUN, as a table (it blocks the audit round): on a COPY of the tree (never the worktree: the
    scripts are build/m4.5e2/il/marker_run.sh and marker_apply.py, the copy under build/m4.5e2/il/m/) every
    range atom the Builder makes gets the marker offset 7777 and the whole self-test corpus is lowered
    without Silicon. Report (i) every case that still STOPS at an internal error, WITH THE SITE'S STRING, in a
    table by site: a stop at a site that instances 10 and 11 settled as a GUARD "by reading" (entry_snapshots,
    `atom`, entry_checks, result_splits, cov_of, leaf_cover_read, given_result_splits' site_root, site_cells,
    the block_* sites, atom_returns' site_var and range_quant, range_places' first tag) REFUTES that reading:
    list it first; (ii) the scan of the emitted text of every case that lowers: a bound, slot, interval end,
    amount or message with `offset_of(<a range atom's formal>)` and no 7777 beside it is a MISSED CONSUMER
    (allow-list the WF lines and say what you allow-listed and why). Save the table as
    build/m4.5e2/il/marker-c3.txt.
 4. given_result_splits' site_var passes `true` since instance 10 (its loud guard is switched off by argument,
    with one positive and nothing to mutate). Add a MUST-FAIL twin where the offset would matter if the split
    compared pointers rather than blocks: a function with `requires(owns_range(p + 1, n))` that returns `p`
    (below the range) and whose caller or ensures uses the result as if it were inside the range: the right
    error, once. Say what the case shows.
 5. "GROUP 2" (instance 10's report, section 6), tests and mutations only: (a) a case that reaches X3b (the
    two range_covers_cell sum sites of call_atoms and the leaf amount of the marked rows: a READ range over
    structures at an offset beside a reads cell and beside a second read range, at a call) and its mutation;
    (b) a STRUCTURE access beside a call whose range is over structures at an offset (the leaf branch of
    cell_outside and atoms_disjoint): just below the range verifies, inside it `unsequenced`; its mutation;
    (c) ONE ATTEMPT at a kept-fraction caller at an offset (record 0060 item 6's listed shape), the one
    program named as giving X3a, X7, M6 and M7 a verdict: run the four mutants against it and report for each
    "Silicon" or "still needle only, because <what the run showed>"; no second attempt; (d) G2's second branch
    (instance 10: the member-array-of-structures branch of atom_returns #2 is unobserved) and instance 11's
    two unobserved branches: one case each if a program can observe it, else "reason read, not run".
THE ZERO FORM'S TEXT DOES NOT CHANGE BY ONE BYTE: (d) over all 3,738 baseline cases, with a command whose
errors are visible. Each C0 loud case of a consumer you build is removed or re-pointed BY NAME.
Extend build/m4.5e2/il/c3-mutations.md so that it is THE table for the audit: one row per consumer of a range
atom's offset (every instance's rows): consumer, function, case, mutation, the FAIL line, and one of
"Silicon", "needle only", "unobserved (reason read, not run)", "guard (read, not shown)".

Snapshots from e2-il69, five conditions RUN locally each time. Hand back at a proved snapshot when your context
passes about 35 minutes, with the state file exact (items done, items left). A hand-back after items 1 to 3
is an expected outcome; say exactly what is left.
Report 12 (build/m4.5e2/il-analyst-report-12.md): snapshot rows with the five conditions' outputs; cases by
name; each framer BUILT or GUARD with its evidence; the marker table's summary; the mutation table; every run
with its command, as "local"; questions (fail closed or unsound first); your token count.
