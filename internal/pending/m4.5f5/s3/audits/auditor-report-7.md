# Audit P (M4.5f5 session 3): payloads (SNAP b6d4c41d against e3ce20d3; binary p1)
(saved by the orchestrator from the auditor's hand-back, in substance; probes in
/tmp/claude-1000/s/204128943183/scratchpad/audit-p/; about 20 of 60 minutes; ~75 Silicon runs, ~75 hook probes)

## Verdict
No blocking issue: no wrong program verified. Five should-fix, notes.

## Issues
1. Should fix (invariant 2): the written fold's payload rows (lower.cpp:10873-10890, fold_stmt -> payload_rows) have no
   must-fail test and no C test (only the positive self-test case partp_written_fold_payload_rows; none of the 49 C
   tests has CERASTES_FOLD/UNFOLD). The rows work: w/w03 verifies; w01 (unwritten) uninitialized at the fold; w02
   (payload freed) permission; w05 (e->a == e->b) the sibling row; both modes. Ask: a positive, the unwritten and
   shared twins.
2. Should fix (invariant 2): the array-of-scalars payload (lower.cpp:10091-10108, encode.cpp:36512-36547) and a nested
   by-value structure in a payload have no must-fail and no C test (the owner later refused both: M8).
3. Should fix: tests/memory/negative/own_payload_reject_string.c:22 pins the literal-count rule (malloc(8 *
   sizeof(char)): "a constant allocation size other than sizeof(T) ... M8"), not the M4.6 character rule (fires only
   for a variable count, s/s4_counted_char.c). Ask: a variable count.
4. Should fix (text): a payload's block rows name the NODE, not the payload, at a call and at a loop's entry and back
   edge (lower.cpp:10167-10171 builds wmsg from i.arg; :10238 passes it to payload_rows; :10115 to block_rows as
   whole_message): y/y02 (free(rec); entries_dispose(e);) "calls entries_dispose without owning the whole allocation
   e points to" when e->rec is not owned; v10, v11, b9, own_payload_shared_record.c:62; at a return the text is right.
5. Should fix: `cerastes_owns(e->rec)` over a node's payload member is accepted (decision 0055 item 3's closure: the
   cell, a fraction of the node's liveness, the record's token/liveness/cells); the record, page and tests do not name
   it; base accepts owns(s->spare) of a holder's non-node member; sound in six probes (b1-b6). Ask: refuse (M8/M4.8)
   or pin with a positive and twin and name it.
6. Note: the M4.8 refusal's new branch (encode.cpp:7944-7953) is pinned at `requires` only; `ensures` over the result
   (r01) and over a parameter (r11) unpinned; other positions refused by older rules.
7. Note: a marked payload has no C test (encode.cpp:36252-36257: ok = false; continue; relies on list_shape_refusal).
8. Note: a payload on a mutual-cycle node is accepted (record item 1 admits it; the briefing listed it under refusals
   in error); checked: vacuity 11/11, unwritten fails.
9. Note: no suite twin fails a payload row at a loop's entry or back edge (the path is shared; rows fire: v10, v11,
   y03, y04).
10. Note: two self-test twins pin only "makes the struct own itself" (selftest_cases60.inc:235, :255).

## Answers (summary)
Held twice or dropped: every case fails as it should (shared record via a written fold or a returned record; freed
payload; handed to a callee; stale pointer; two payloads of one type sharing a block; a stack object; a counted int
block); unwritten cells caught at a return, call, loop entry, back edge, written fold; leak rows right (branch return,
recursion, loops); 34 C and 15 C++ pointee forms refused or correctly accepted; every string route refused at the
allocation; the four retired self-test cases' replacements cover the old data; vacuity: every marker fails (28/28,
14/14, 11/11, 5/5); no other program changes (696 tests, 3770 files identical between i3 and p1); no inhale/assume.
Not run: the full regeneration and vprdiff, Silicon over the 15 new self-test cases, run_tests.py, mutation, the lint,
the docs, check.sh; p1 vs SNAP checked by mtimes and a clean diff, not by a rebuild.
