# Re-read P (M4.5f5 session 3): the fixes after Audit P and the owner's answer (SNAP 89a78a25 against b6d4c41d; p2)
(saved by the orchestrator from the auditor's hand-back, in substance; probes in
/tmp/claude-1000/s/204128943183/scratchpad/rr-p/)

## Verdict
No blocking issue: no wrong program verified; the fix emits no new Viper. Two should-fix, notes.

## Issues
1. Should fix (fails closed): the contract refusal misses the dereference of a payload pointer: encode.cpp:18551 calls
   place_through_payload only in the member-place branch; the `*P` branch (:18611-18653) has no check; the backstop
   (check.cpp:6126-6139) matches only the payload's own MemberAddr. `cerastes_owns(*e->val)`, `cerastes_reads(*e->val)`,
   `cerastes_owns(*e->rec)`, `cerastes_owns(*r->val)` over the result in requires/ensures emit a .vpr; Silicon:
   `permission` at the contract line ("the contract of f1 reads e->val without owning it"). In a loop invariant they
   are refused M8 (:19081 walks the pointer expression). The record's "a place reached through it, each rejected at
   its C line" does not hold for this spelling.
2. Should fix (invariant 2): the loop-invariant refusal branch (encode.cpp:19081-19089) has no test; only
   own_payload_reject_owns_member.c:21 (owns of the direct member in a requires); no invariant, reads, through-place,
   ensures or result pin.
3. Note: owns_block and live through the payload member are accepted in a loop invariant (unchanged from p1; sound in
   four probes); outside the refusal's letter (owns/reads) though its text says "no atom names it"; the check.cpp
   backstop cannot match live (its operand is the loaded pointer). The owner's call whether M8 covers them.
4. Note: check.cpp's backstop (1354-1364) and the agreement net (encode.cpp:36678-36683) are negative in form (refuse
   Array, Struct); equal to the reader's positive rule only because VIR has six kinds; suggest is_int || is_bool ||
   is_ptr.
5. Note (stale texts): own_payload_loop_entry_record_freed.c:4 and _back_edge_record_freed.c:4 ("names the node");
   selftest_cases60.inc:466 ("M4.8 backstop"); encode.cpp:1845-1846 (place_through_element's comment above
   place_through_payload).
6. Note: the loop entry and back-edge texts are not pinned as text (only the call's, selftest_cases60.inc:373-374).
7. Note: a literal NULL argument's map text "the whole allocation `NULL->rec` points to" (72 lines; the row cannot
   fire). Cosmetic.
8. Note (invariant 1, for visibility): ten Part P tests' lines moved by -2 (reshape); two first-run corrections; all
   documented in test-mutator2 reports 6, 7, 10.
9. Note: own_payload_reject_marked.c pins tag and line at the link (L14); the message names p, ref_to_uninit, M8.

## Answers
(1) Positive identification: yes (32 C and 24 C++ shapes; every array/by-value structure refused at the payload member,
M8; accepted shapes byte-identical on p1 and p2). (2) Complete for the member and member-through places; incomplete for
`*payload` in contracts (issue 1); base behaviour kept for owns(e->key), owns(s->spare). (3) Yes: the rows name the
payload at the loop entry, back edge, call, return, written fold; p2/vpr-p1 vs p2/vpr: 72 map files differ, every
changed line exactly X -> X->m; no .vpr differs. (4) No silent drop, by reading (an array part hits internal_error).
(5) The new tests real for those run. Not run: run_tests.py, the self-test binary, the lint, mutation, docs, check.sh.
