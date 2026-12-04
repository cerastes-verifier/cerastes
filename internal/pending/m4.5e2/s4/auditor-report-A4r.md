# Audit A4r (M4.5e2 session 4): scoped re-read of the fix for A4 issue 1 (D3, entry places only)
(Saved by the orchestrator from the hand-back; probes copied to build/m4.5e2/s4/audit-A4r/src/.)
Snapshot refs/tmp/e2-s4-d3b (2d11617e) vs e2-s4-d3a (44ee8ab3), src only; worktree src byte-identical; ~45 runs.
VERDICT: no blocking finding. No wrong program verifies. A4's issue 1 is fixed as amended record 0065 item 14 decides.
1. SHOULD FIX (tests only; no defect): nothing pins that the entry places read the FORMALS, not the body copies
   (lower.cpp:12266 body_env(), 12283-12293 count/offset/guard); a regression would bring back A4's exit 3 (not unsound).
   Probes ready (src/): n3_count_assigned.c (n = n + 1 before the loop: entry permission row :16; -DOK verifies);
   n2b_guard.c (requires flag == 0 || owns_range(a, n); body guard flag != 0 verifies; -DASSIGNFLAG entry row :14);
   n4_offset.c (owns_range(a + 1, n): slots [1, n+1) verify; from 0 or up to n+2 entry row :11); n1_second_atom.c
   -DWRITE (loop writes b[0] == a[n], owned through b's atom: invariant-preserved :11); uncovered: f11 (loaded place
   false alarm) and reads_range (n5_reads.c verifies).
2. Note (wording): for the listed false alarms f8, f11 the sentence "reads the entry value of `a[k]`, which the
   function's `requires` does not own" (lower.cpp:6910-6911) is untrue (owned through a cell atom or a loaded place);
   the comment at 6908-6909 says "does not own through a range atom". Word the message so, or state it in the record.
3. Note: site_guard under CMode::Inv with a heap-reading guard raises an internal error and returns null (10360-10365):
   safe only because internal errors are fatal (2795); unreachable from C (n7_heap_guard.c refused by the encoder,
   decision 0060 item 4). Not determined: whether check.cpp refuses such a guard in hand-built VIR.
4. Note: the encode.cpp change is text only (mechanical check: identical with literals blanked); 9 hunks, 9 messages,
   11 occurrences replaced. About 18 other texts still say "M4.5e2" (lines 178, 180, 182, 2672, 8825, 8847, 8961, 8963,
   13396, 13397, 15180, 16677, 16678, 20201, 22270, 22297, 22565, 22653): not determined which are stale.
5. Note: the backstop (12247-12255) is reachable only as an internal error (routing traced: old_in_invariant ->
   deref -> fq_loop_read consumes the request; non-entry branches closed by the internal error at 12346-12353).
6. Note: the builder's report reproduced; its finding 2 stands (item 14's "Decided" sentence superseded by the
   amendment bullet).
Checks 1-5 hold: inside every old(...) only formals, the binder and the unassigned body copy of the quantifier's
argument; each hit has the requires' bounds; the framing row asserted before the loop and at the back edge over entry
hits only; bases/counts/offsets/guards over formals; filter admits only OwnsRange/ReadsRange of requires, no via, no
global, no array part, scalar element; the plain read keeps the loop's places (f12b vpr L92 vs L93); inc_all and the
D3 tests as expected; no inhale/assume/axiom. Selftest 4111/735/0 identical to il/d3c/vir.
Not run: run_tests.py (the untracked C tests listed, not executed), Silicon on the 7 new .vpr, check.sh, format, native-ok.
