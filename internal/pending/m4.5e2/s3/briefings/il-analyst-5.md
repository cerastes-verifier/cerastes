[Read build/m4.5e2/briefings/common.md first: it is the first half of this briefing.]

Your role is il-analyst, instance 5. Yours: src/vir/** and src/viper/** (lower.cpp, check.cpp, vir.*,
lowered.*, emit.cpp, selftest.cpp, selftest_cases43.inc). Never yours: src/backend, tests/, scripts/. You are
the only holder of your files. Your lane is ~/cerastes-e1e2/il (clean at refs/tmp/e2-il47); the baseline of the
VIR self-test's output is ~/cerastes-e1e2/base/build/e2s3-base/vir. The box table in force is `window`.

You continue from build/m4.5e2/il-analyst-state.md; read it first (the last proved snapshot is e2-il47: C0, C1
and item 7's part of C2; the next free name is e2-il50), then build/m4.5e2/il-analyst-report-4.md (what C1
built and left) and build/m4.5e2/il-analyst-report-3.md section 5 (the consumer table with the loud site of each
consumer: range_count and range_base and their site strings). Read record 0065 items 7 (the bullet on
`*(p ± i)` in a contract), 8 and 9 with every amendment paragraph (the record's last commit is 48fb3ee5), record
0060 items 4 and 5 (the range atom's Viper meaning; element reads in contracts and f__wf), and the il-inventory's
section on spike S52 row (a) (internal/il-inventory.md: search "S52 rows (a), (b) and (e)"): the bounds
`offset_of(p) + k` and `(offset_of(p) + k) + n`, the shape line's `0 <= k`, the trigger unchanged. The audit
(round C-a) is reading e2-il47 now: its fixes come to a later instance. edg-backend's encode.cpp in the worktree
is not yours.

TASK, in this order, each a proved snapshot (five conditions RUN, as before):

L. C1's leftovers (snapshot e2-il50): cases for a pointer DIFFERENCE and for an ORDERING in a loop invariant
   (positive: `a <= q && q <= a + n` and `q - a == i` as invariants of a loop that steps an index, no pointer
   dereference through q needed; failing: the one-object row of the difference as the invariant's obligation;
   the ordering's negation), a case for the ordering in a callee's ensures seen by a caller and one where the
   function's return must establish it (Ret mode), a mutation for C1a's bound row in the invariant and check
   positions (the report says only Wf was mutated); the two stale comments ("Nothing reads it yet" at annot_,
   "Code only" at ptr_diff).

C3a, THE CALLEE'S SIDE of a range atom at an offset (snapshot e2-il51). This is the first sub-step that BUILDS
consumers; the encoder still refuses every atom with an offset (its final refusal stays until all of C3 is in),
so your cases are VIR self-test cases only.
 - The REQUIRED `off` parameter (question 513): the range helpers that take a base and a count (range_quant,
   in_range, range_shape, range_disjoint, place_disjoint, leaf_in_range, leaf_ranges_disjoint,
   range_covers_cell, cell_outside, atoms_disjoint, range_place_hit, and the carriers S, Acc::Atom, RangePlace,
   ApplyConj) gain a required offset parameter or field with NO default, so that the compiler lists every
   caller. A caller you do not build in this sub-step passes the atom through range_count/range_base as today
   (still loud on a non-zero offset) and passes a literal "no offset": every such call is marked with a comment
   tag `C3-PENDING <site>` that the last C3 sub-step must leave none of (grep is the check).
 - Build, for a non-zero offset k: range_atom_value (record 0060 item 4 with lo = offset_of(p) + k, hi =
   (offset_of(p) + k) + n; the shape line gains `0 <= k`, written for a literal k too, and its bound conjunct
   reads (offset_of(p) + k) + n <= len; the trigger loc(block_of(p), slot) unchanged; a structure pointee's
   range leaves and per-slot member lengths follow the same bounds); THE ZERO FORM'S TEXT DOES NOT CHANGE BY ONE
   BYTE (condition (d) proves it over all older cases); wf_method and wf_keep_facts (f__wf: the count's and the
   offset's own obligations as rows, the framing interval for an element read with the offset, the
   partners-by-path row); contract_read's framing (an element read p[e] in the contract is framed by a range at
   an offset through the interval lo <= offset_of(p) + e < hi);
 - item 7's and item 3's element read `*(p ± i)` and `cerastes_old(*(p ± i))` in a requires and an ensures:
   it is the element read p[±i] and takes record 0060 item 5's element path, with its framing row and its
   refusals (your predecessor made check.cpp refuse it so that it could not reach an exit 3: lift that refusal
   for a requires and an ensures when you build it; in a loop invariant say what the code path does today and
   build it only if it is the same path);
 - the element atom (record item 9) needs nothing of its own in the lowering: it is the range atom with offset
   i and count 1; one case shows it (owns(p[i]) with a read of p[i] in the same clause).
 Cases e2c3a_*: a callee that requires owns_range(p + k, n) and reads and writes p[k], p[k + n - 1] (verifies);
 twins: a read at p[k - 1] and at p[k + n] (state the room so that each is ONE error: record item 8's last
 paragraph), a negative symbolic k (the function's own body is then vacuous: say what the case shows), a
 contract read outside the offset range (f__wf's permission row), reads_range at an offset written through, a
 structure pointee. Each consumer you build loses its loud C0 case BY NAME in your report (removed, or
 re-pointed to a consumer still loud), and gets ONE DROPPED-OFFSET MUTATION that makes a named case fail: the
 table (consumer, function, case, mutation, the FAIL line) is audit round C-b's first input; write it into
 build/m4.5e2/il/c3-mutations.md and extend it in every later sub-step.

Do L and C3a; if your context passes about 35 minutes before C3a is proved, hand back at the last proved
snapshot with the state file exact. NOT in this instance: the call rows, the returns, the sequencing interval,
the loop places, the markers, the pure-application framers (C3b, C3c), the quantifier's and application's
offset argument and the tie (C4).

Report 5 (build/m4.5e2/il-analyst-report-5.md): the snapshot rows with the five conditions' outputs; cases by
name; consumers built and consumers still loud; the mutation table so far; `grep -c C3-PENDING`; questions
(fail closed or unsound first); your token count.
