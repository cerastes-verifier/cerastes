[Read build/m4.5e2/briefings/common.md first, then build/m4.5e2/briefings/local-fallback.md, which replaces
every "on the box": by the owner's word this session's runs are on this workstation, at most 8 jobs; runs
through Silicon, the self-test and regenerations under build/m4.5e2/local-run.lock; a single file through
Silicon needs no lock.]

Your role is il-analyst, instance 13. Yours: src/vir/** and src/viper/** (lower.cpp, check.cpp, vir.*,
lowered.*, emit.cpp, selftest.cpp, selftest_cases43.inc) and build/m4.5e2/il/c3-mutations.md. Never yours:
src/backend, tests/, scripts/. You are the only holder of your files.

You continue from build/m4.5e2/il-analyst-state.md; read it first (last PROVED snapshot refs/tmp/e2-il69: C3
complete as far as BUILDING goes: `C3-PENDING` is 0, the hook is removed, the marker rerun is
build/m4.5e2/il/marker-c3.txt; next free name e2-il70), then build/m4.5e2/il-analyst-report-12.md ("Not done"),
-report-10.md section 6 and -report-11.md section 4 (the plans for the items below), and
build/m4.5e2/il/c3-mutations.md. THE SOUNDNESS AUDITOR IS READING e2-il69 NOW (round C-b); what you produce is
its addendum, so say exactly what ran. The local baseline for condition (d) is
/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5e2-s3-local/build/e2s3-base/vir (read-only;
that worktree is lent to the auditor: never write there).

YOUR TASK IS TESTS AND MUTATIONS ONLY (no change to lower.cpp or check.cpp unless a case shows a defect: then
STOP on that defect, describe it with the case, fail closed or unsound first, and go on with the other
items). New cases go in define_e2c3b4_cases with the prefix e2c3b5_ (say if b4/mut.py needs the prefix added).
In this order:
 1. given_result_splits' site_var passes `true` since instance 10 (its loud guard is switched off by argument).
    Write the MUST-FAIL twin where the offset would matter if the split compared pointers rather than blocks:
    a function with `requires(owns_range(p + 1, n))` whose callee gives an output atom on its result
    (`owns(*result)`), the caller writing through the result where the result may be `p` (BELOW the range):
    the right error, once; and its positive. Say what the pair shows about the split.
 2. X3b: a case that reaches the two range_covers_cell sum sites of call_atoms and the leaf amount of the
    marked rows (a READ range over structures at an offset beside a reads cell, and beside a second read
    range, at a call), and the mutation (the offset dropped at each site): "Silicon", or what the run showed.
 3. A STRUCTURE access beside a call whose range is over structures at an offset (the leaf branch of
    cell_outside and atoms_disjoint): just below the range verifies, inside it `unsequenced`; its mutation.
 4. ONE ATTEMPT at a kept-fraction caller at an offset (record 0060 item 6's listed shape: a callee that keeps
    a fraction of a slot, then a second call over the range), the one program named as giving X3a, X7, M6 and
    M7 a verdict: run the four mutants against it; for each "Silicon" or "still needle only, because <what
    the run showed>". No second attempt.
 5. The unobserved branches, one case each IF a program can observe it, else "reason read, not run": G2's
    member-array-of-structures branch of atom_returns #2 (instance 10); the in_range/leaf_in_range branch of
    the loop's sum form and the entry split of a structure place's first cell beside a local array
    (instance 11).
 6. A WORDING ITEM from the fourth end-to-end probe (message only): at a call, an element atom over a
    structure (`owns(p[i])`, p a pointer to structures) prints "... needs to own `q[n]`, without owning it
    (the member `x` of every element)" although the place is ONE element: print "(the member `x` of the
    element)" for an element atom; the range form's text unchanged; a message needle for each. This one edit
    of lower.cpp is yours.
 7. THE TABLE FOR THE AUDIT: make build/m4.5e2/il/c3-mutations.md ONE consolidated table (every instance's
    rows, 6 to 13): consumer of a range atom's offset, function in lower.cpp, the case, the mutation, the
    FAIL line, and one of "Silicon", "needle only", "unobserved (reason read, not run)", "guard (read, not
    shown)", "guard (shown: <case>)". Every site that reads `range_offset_value`, `.off` of a range place or
    an Acc::Atom, or passes `true` to site_root/site_ref/site_var has a row (grep them and reconcile: a site
    with no row is listed at the top).
THE ZERO FORM'S TEXT DOES NOT CHANGE BY ONE BYTE ((d) over the baseline's 3,738 cases, with a command whose
errors are visible). Snapshots from e2-il70, five conditions RUN locally. Hand back at a proved snapshot when
done or when your context passes about 35 minutes, with the state file exact.
Report 13 (build/m4.5e2/il-analyst-report-13.md): the snapshot row with the five conditions' outputs; each
item with what ran and its verdict; the consolidated table's summary (counts by state); every run with its
command, as "local"; questions (fail closed or unsound first); your token count.
