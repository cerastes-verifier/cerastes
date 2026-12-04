[Read build/m4.5e2/briefings/common.md first: it is the first half of this briefing.]

Your role is il-analyst, instance 6. Yours: src/vir/** and src/viper/** (lower.cpp, check.cpp, vir.*,
lowered.*, emit.cpp, selftest.cpp, selftest_cases43.inc). Never yours: src/backend, tests/, scripts/. You are
the only holder of your files. Your lane is ~/cerastes-e1e2/il (clean at refs/tmp/e2-il53); the baseline of the
VIR self-test's output is ~/cerastes-e1e2/base/build/e2s3-base/vir. The box table in force is `window`.

You continue from build/m4.5e2/il-analyst-state.md; read it first (last proved snapshot e2-il53: C0, C1, item
7's C2, C1's leftover cases, and C3a's Step A: the required `off` parameter on the range helpers, 45 call sites
tagged `C3-PENDING`; next free name e2-il54), then build/m4.5e2/il-analyst-report-5.md (Step A as built; its
section on what Step B needs; the probe that showed a callee's first loud site) and
build/m4.5e2/il-analyst-report-3.md section 5 (the consumer table with each loud site's string). Read record
0065 items 7 (the bullet on `*(p ± i)` in a contract), 8 and 9 with every amendment paragraph (the record's
last commit is 48fb3ee5), record 0060 items 4, 5 and 9, and internal/il-inventory.md's section "S52 rows (a),
(b) and (e)" (the fixtures tests/viper-smoke/memory/s52_a_*.vpr are the model text: bounds offset_of(p) + k and
(offset_of(p) + k) + n, `0 <= k` in the shape line, the trigger unchanged). The audit (round C-a) is reading
C0, C1 and C2 now; its fixes go to a later instance. edg-backend's encode.cpp in the worktree is not yours.

YOUR TASK IS C3 STEP B1: A CALLEE WHOSE CONTRACT HOLDS A RANGE ATOM AT AN OFFSET, COMPLETE. Your predecessor's
probe suggests that a callee cannot be emitted until the function's own return rows read the offset too, so the
unit of this step is "everything a function with `requires(owns_range(p + k, n))` (with or without its ensures
partner) needs to be lowered and verified when NOBODY CALLS IT and it has NO LOOP". The encoder still refuses
every atom with an offset (its final refusal stays until all of C3 is in): your cases are VIR self-test cases.
Build, each reading the offset through the `off` parameter of Step A (removing the `C3-PENDING` tag there) and
no longer through the loud range_count/range_base for that site:
 - range_atom_value (Method and Wf modes: record 0060 item 4 with lo = offset_of(p) + k, hi = (offset_of(p) +
   k) + n; the shape line `0 <= k`, written for a literal k too; a structure pointee's range leaves and
   per-slot member lengths on the same bounds);
 - site_root and site_var: the required argument "this caller reads the offset itself" your predecessor
   proposed; every caller you do not build passes false with a `C3-PENDING site_root@<fn>` tag and stays loud;
 - wf_method and wf_keep_facts (f__wf: the offset's own obligations, as the count's; the framing interval of an
   element read; the partners-by-path row), and contract_read (an element read p[e] in a requires or ensures is
   framed by a range at an offset through lo <= offset_of(p) + e < hi);
 - the function's own return rows for its ensures range atom at an offset (range_returns, atom_returns: record
   0060 item 9: the marked rows, the shape row, the flags, the type's range, the liveness sum, the sum form
   where two read atoms of one field may overlap), and whatever the entry needs (entry_checks, the liveness
   case splits);
 - the body's accesses: a read and a write of p[i] in the body must find the permission of a range at an
   offset (they should, the quantifier is over absolute slots: show it with cases, and say which function, if
   any, had to change);
 - item 7's and item 3's element read `*(p ± i)` and `cerastes_old(*(p ± i))` in a requires and an ensures:
   the element read p[±i] on record 0060 item 5's path (lift the check.cpp refusal your predecessor's
   predecessor added, for a requires and an ensures; in a loop invariant build it only if it is the same code
   path, and say so);
 - the element atom (record item 9) is the range atom with offset i and count 1: one case, with a read of p[i]
   in the same clause.
THE ZERO FORM'S TEXT DOES NOT CHANGE BY ONE BYTE: condition (d) over all older cases proves it at every snapshot.
Cases e2c3b1_*: a callee with requires and ensures owns_range(p + k, n) that reads and writes p[k] and
p[k + n - 1] (verifies); the partnerless callee (it keeps the range); reads_range at an offset; twins, each ONE
error (state the room: record item 8's last paragraph): a read at p[k - 1], at p[k + n], a write through
reads_range, a contract read outside the range (f__wf's permission row), a return that does not hold the range
(a callee that frees or passes it on is not available: use a wrong partner path or a kept cell), an ensures at
the same offset over a body that is fine but a caller... (no callers yet); a negative symbolic k (say what the
case shows: the callee's body is vacuous under `0 <= k`); a structure pointee. Each consumer you build loses its
loud C0 case BY NAME in your report (removed, or re-pointed to a consumer still loud) and gets ONE
DROPPED-OFFSET MUTATION that makes a named case fail: the table (consumer, function, case, mutation, the FAIL
line) goes into build/m4.5e2/il/c3-mutations.md (new; later sub-steps extend it; it is audit round C-b's first
input). A mutation is one rebuild per consumer, not one rebuild for all.
Snapshots from e2-il54 on, each with the five conditions RUN (as your predecessors: (a) compile and format;
(b) the self-test, 0 problems, both counts; (c) the new lowering cases through scripts/run_tests.py
--expect-passed <n> in lane il over a directory holding exactly them; (d) every older output byte-identical to
the baseline, removed or re-pointed cases named; (e) the mutations). Snapshot at the first point where a callee
verifies (even before every twin exists), then continue.

NOT in this instance: a CALLER of such a function (call_atoms, the call's interval and register_access, the
caller's view of the returned range), loops (range_places and the invariant framers), markers, the
pure-application framers, the quantifier's and application's offset argument and the tie. Their sites keep
their `C3-PENDING` tags and their loud helpers.

Hand back at a proved snapshot when your context passes about 35 minutes, with the state file exact. Report 6
(build/m4.5e2/il-analyst-report-6.md): the snapshot rows with the five conditions' outputs; cases by name;
consumers built and consumers still loud; the mutation table; `grep -c C3-PENDING src/vir/lower.cpp`; questions
(fail closed or unsound first); your token count.
