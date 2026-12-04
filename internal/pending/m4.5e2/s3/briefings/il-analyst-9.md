[Read build/m4.5e2/briefings/common.md first, then build/m4.5e2/briefings/local-fallback.md, which replaces
every "on the box": by the owner's word this session's runs are on this workstation, at most 8 jobs, one heavy
run at a time under build/m4.5e2/local-run.lock.]

Your role is il-analyst, instance 9. Yours: src/vir/** and src/viper/** (lower.cpp, check.cpp, vir.*,
lowered.*, emit.cpp, selftest.cpp, selftest_cases43.inc). Never yours: src/backend, tests/, scripts/. You are
the only holder of your files.

You continue from build/m4.5e2/il-analyst-state.md; read it first (last proved snapshot refs/tmp/e2-il60: C0,
C1, C2's item 7 part, C3 Step B1 = a function whose OWN contract holds a range atom at an offset, the element
read `*(p ± i)` in a contract, audit round C-a's fixes; next free name e2-il61), then
build/m4.5e2/il-analyst-report-6.md and -7.md (B1 as built and proved: range_offset_value, the `reads_offset`
argument of site_root/site_ref/site_var, the `off` parameter of the range helpers, what is still tagged
`C3-PENDING`; build/m4.5e2/il/c3-mutations.md: mutations M4 (range_returns' shape row) and M6, M7 (wf_method's
ties) are so far caught by a text needle only, because only a CALLER consumes those facts). Read record 0065
item 8 with all its amendment paragraphs (the record's last commit is 37fc322e) and record 0060 item 8 IN FULL
(the call rows: the base and the count bound to locals first; the shape row; the separation rows; the marked
rows; the sums) and item 6 (amounts at a call). The local baseline exists: condition (d) compares with
/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5e2-s3-local/build/e2s3-base/vir (3,738 cases'
files; read-only for you: never write into that worktree).

YOUR TASK IS C3 STEP B2: A CALLER of a function whose contract holds a range atom at an offset (range or
element atom, owns or reads), complete. Build, each reading the offset through the `off` parameter or field
and losing its `C3-PENDING` tag and its loud helper:
 - call_atoms: the S build gains the offset (the callee's offset expression over the call's arguments,
   substituted as the count is; BOUND TO A LOCAL FIRST with the base and the count: record 0060 item 8, so no
   row's base, bounds, count or amount reads the heap and no trigger holds `+`); the shape row
   `!(p == null || !WF(p) || k < 0 || n < 0 || len(block_of(p)) < (offset_of(p) + k) + n)`; the liveness row;
   the SEPARATION rows (a range at an offset against a cell, against another range, at an offset or not: the
   interval tests with lo = offset_of(p) + k); the "x in range r" SUM TERMS of a reads cell and the sum form of
   two reads ranges that may meet; the marked rows (value, then flag) over the offset bounds; the flags; the
   type's range; the amounts (record 0060 item 6: the first slot of the range is offset_of(p) + k, not
   offset_of(p): range_row_amount and rp_slot);
 - the call's interval for sequencing (the Acc::Atom built in `call`, register_access, cell_outside,
   atoms_disjoint, place_disjoint): an access beside a call is `unsequenced` exactly when it may lie inside
   [offset_of(p) + k, offset_of(p) + k + n): a missed offset here LOSES an `unsequenced` row (unsound) or adds
   a false one; cases for both sides (an access to the element just below the offset range beside the call
   verifies; an access inside it is reported);
 - what the caller knows after the call: the callee's ensures range at an offset handed back (the caller's
   permissions over exactly the offset interval return; values under an owns range are the ensures'; under a
   reads range they are kept: the wf_method ties M6 and M7), a partnerless requires (the callee keeps it: the
   caller has lost exactly the offset interval), atom_returns #2 and #3 if a caller's program reaches them;
 - a DERIVED base at the call with a callee at an offset: `f(&a[1], 2)` and `f(a + j, n)` where f requires
   owns_range(p + 1, n): the bounds compose (offset_of(arg) + k);
 - recursion: `void fill(int *p, int k, int n) requires(owns_range(p + k, n))` calling itself with k + 1 and
   n - 1 (a decreases(n)); and the element atom at a call (`set_at(a, 2)` with owns(p[i])).
Cases e2c3b2_*: positives for each of the above; twins, each ONE error unless the record says two: a caller
whose array is one short for the offset range (`permission` at the call: the shape row), a negative symbolic k
passed (the shape row), a null base, the range not owned (marked row), an element not initialised (the flags
row), two ranges that overlap only because of their offsets (separation), a cell argument inside the offset
range (separation) and just below it (verifies), the access beside the call inside the range (`unsequenced`),
the caller reading an element the callee kept, the caller assuming a value the ensures does not give.
MUTATIONS, each ONE rebuild, each must FAIL A NAMED CASE IN SILICON (your predecessor's CERASTES_SELFTEST_SKIP_TEXT
lets a mutant's text through to Silicon): the offset dropped in the shape row; in each separation row; in the
sum term; in the marked rows' lower bound and in their upper bound; in the amount's first slot; in the
sequencing interval; and AGAIN M4, M6 and M7 of the callee's table, which a caller's case must now catch in
Silicon (if one still is needle-only, say exactly why no caller can observe it). Extend
build/m4.5e2/il/c3-mutations.md with a row per consumer: consumer, function, case, mutation, the FAIL line,
"Silicon" or "needle only".
THE ZERO FORM'S TEXT DOES NOT CHANGE BY ONE BYTE: (d) over all 3,738 baseline cases.
Each C0 loud case of a consumer you build is removed or re-pointed BY NAME. `grep -c C3-PENDING` goes into the
report with the list of what is left (it should be the loop places, the invariant framers, the markers, the
pure-application framers and the quantifier's argument: C3 B3 and C4).

Snapshots from e2-il61, five conditions RUN locally each time. Snapshot first when a caller of an owns range
at an offset verifies with its one-short twin failing; then continue. Hand back at a proved snapshot when your
context passes about 35 minutes, with the state file exact (what is built, what is left of B2).
Report 9 (build/m4.5e2/il-analyst-report-9.md): the snapshot rows with the five conditions' outputs; cases by
name; consumers built and still loud; the mutation table; every run with its command, as "local"; questions
(fail closed or unsound first); your token count.
