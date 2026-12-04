[Read build/m4.5e2/briefings/common.md first, then build/m4.5e2/briefings/local-fallback.md, which replaces
every "on the box": by the owner's word this session's runs are on this workstation, at most 8 jobs, one heavy
run at a time under build/m4.5e2/local-run.lock.]

Your role is il-analyst, instance 10. Yours: src/vir/** and src/viper/** (lower.cpp, check.cpp, vir.*,
lowered.*, emit.cpp, selftest.cpp, selftest_cases43.inc). Never yours: src/backend, tests/, scripts/. You are
the only holder of your files.

You continue from build/m4.5e2/il-analyst-state.md; read it first (last PROVED snapshot refs/tmp/e2-il64 = C3
Step B2 as far as built: a CALLER of a function whose contract holds a range atom at an offset: call_atoms and
the call's interval; the worktree's src/vir and src/viper equal it; next free name e2-il65), then
build/m4.5e2/il-analyst-report-9.md IN FULL (section 5 = what is left of B2; section 4 and
build/m4.5e2/il/c3-mutations.md = the mutation table; build/m4.5e2/il/b2/{mut.py,needle.py} = the mutation
runners, which rewrite lower.cpp and restore it from a `final/` copy: make your own final copy first) and
build/m4.5e2/il-analyst-report-3.md section 5 (the consumer table). Read record 0065 item 8 with its amendment
paragraphs (the record's last commit is c99197b3) and record 0060 items 6 (amounts at a call; the kept
fraction), 8 (call rows) and 9 (returns: the rows of an ensures with a range atom beside a cell or a second
range). The local baseline for condition (d) is /home/mborland/Documents/cerastes/cerastes/.claude/worktrees/
m4.5e2-s3-local/build/e2s3-base/vir (read-only for you; never write into that worktree).

`grep -c C3-PENDING src/vir/lower.cpp` is 41. A site tagged `false /* C3-PENDING ... */` is LOUD (an internal
error) on a range atom at a non-zero offset; that is fail closed, but an internal error on a program the record
accepts is a stop of this part, so every tag must end in one of two states:
 (BUILT) a program the record accepts reaches the site with a non-zero offset: the site reads the offset, has a
   positive case and a twin, and ONE dropped-offset mutation that FAILS A NAMED CASE IN SILICON;
 (GUARD) no program can reach it with a non-zero offset: the tag becomes a comment that names the test that
   excludes it (the predicate, by name, and where it is applied), the loud guard stays, and the reason is shown,
   not read: a self-test case through the hook Builder::set_test_range_offset that reaches the guard and is
   refused, or the checker rule that refuses the program first, with its case.
A tag you cannot settle either way is listed as OPEN with what you tried.

YOUR TASK: C3 STEP B2 COMPLETED = B2's leftovers and EVERY TAG THAT IS NOT a loop place, a marker, a
pure-application framer or the quantifier's argument (those are the next two instances': range_places,
pf_atom_quants, apply_frame, wf_method #4, wf_keep_facts; do not touch them). In this order, a snapshot with
the five conditions after each group:
 GROUP 1, the return side (record 0060 item 9): atom_returns' five tags (site_var, range_quant,
   range_covers_cell, #2, #3). The program that reaches them: a callee whose ENSURES holds a range atom at an
   offset beside a cell atom of another parameter, and beside a second parameter's range (at an offset or not):
   `void f(int *p, int *q, int n) requires(owns_range(p + 1, n) && owns(*q)) ensures(owns_range(p + 1, n) &&
   owns(*q))`, the reads forms (the sums), a structure pointee. Twins: the body gives away an element of the
   offset range (ONE `permission` at the return), q inside the offset range at a caller (separation), an
   ensures range one longer than the requires' (refused, or its row). Mutations per built tag.
 GROUP 2, B2's leftovers: (a) a case that reaches X3b (the two range_covers_cell sum sites of call_atoms and
   the leaf amount of the marked rows: a READ range over structures at an offset beside a reads cell and beside
   a second read range) and its mutation; (b) a STRUCTURE access beside a call whose range is over structures
   at an offset (the leaf branch of cell_outside and atoms_disjoint): just below the range verifies, inside it
   `unsequenced`; its mutation; (c) ONE ATTEMPT at a kept-fraction caller at an offset (record 0060 item 6's
   listed shape: a callee that keeps a fraction of a slot), the one program your predecessor names as giving
   X3a, X7, M6 and M7 a verdict in Silicon: build the case, run the four mutants against it, and report for each
   "Silicon" or "still needle only, because <what the run showed>". Do not spend a second attempt: what stays
   needle-only goes to the audit round by name.
 GROUP 3, the rest, each tag settled BUILT or GUARD: result_splits and given_result_splits (a function with a
   range atom at an offset that RETURNS a pointer: `int *g(int *p, int n) requires(owns_range(p + 1, n))
   ensures(owns_range(p + 1, n) && result == p + 1)` and a caller that writes through the result; the result
   compared with a site at an offset), entry_snapshots, entry_checks, `atom` (8 tags: say first which programs
   reach `atom` at all: written atoms; a range atom written in an invariant is Part D's and refused today),
   cov_of, leaf_cover_read, site_cells, and the four block_* tags (owns_block sites: your predecessor's reading
   is "never a range atom"; show it).
Each C0 loud case of a consumer you build is removed or re-pointed BY NAME. Do NOT remove the hook
Builder::set_test_range_offset (the next instance does, when the last loud site is built).
THE ZERO FORM'S TEXT DOES NOT CHANGE BY ONE BYTE: (d) over all 3,738 baseline cases, shown with a command
whose errors are visible.
Extend build/m4.5e2/il/c3-mutations.md: consumer, function, case, mutation, the FAIL line, "Silicon" or
"needle only".

Snapshots from e2-il65, five conditions RUN locally each time. Hand back at a proved snapshot when your context
passes about 35 minutes, with the state file exact: the tags settled (BUILT / GUARD, by name), the tags left
with the group they are in, `grep -c C3-PENDING`. A partial hand-back at a proved snapshot is the expected
outcome if the groups do not fit: the next instance continues from your state file.
Report 10 (build/m4.5e2/il-analyst-report-10.md): snapshot rows with the five conditions' outputs; cases by
name; each tag with its state and its evidence; the mutation table; every run with its command, as "local";
questions (fail closed or unsound first); your token count.
