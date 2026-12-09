# Audit C (M4.5f5 session 3, Part C): SNAP c252b5c7 against BASE 545e5da5, frozen binaries c3
(saved by the orchestrator from the auditor's hand-back, in substance; probes, outputs and kept Viper in
/tmp/claude-1000/s/204128943183/scratchpad/audit-c/ (S); about 27 of 90 minutes)

## Verdict
No blocking issue: about 70 probe programs and the reproduced proofs; no wrong program verified, the tool never hung
or crashed, no existing program's Viper or rejection changed. Two should-fix (test coverage), seven notes.

## Issues
1. Should fix (tests; invariants 2 and 3): the reader's new refusals over a mutual cycle have no test: a by-value
   member in a mutual owning cycle (encode.cpp:36118-36123, 36204-36209, 36216-36220, 36233-36236; probes
   S/q1_byval_a.c..f.c, all exit 2; own_list_reject_cycle_by_value.c covers only the non-node branch); a payload
   beside the links of a mutual-cycle node (encode.cpp:36210-36215; S/q1_payload.c); check.cpp's by-value text at
   three sites (check.cpp:498, 528, 572) with one self-test case (which site it reaches not determined); cycle length:
   the suite stops at three (S/q1_cyc5.c, five in reverse order, verifies; S/q1_cyc5_bad.c reports its three faults).
2. Should fix (test) / note (code): the member-level marked-leaf refusal (encode.cpp:36240-36247) calls holds_list ->
   vir::is_node of structures still being read (vir.h:1369 says never); with a mutual cycle it is skipped in more
   declaration orders: S/q1_marked1.c and q1_marked3.c caught only by the atom-level backstop, q1_marked2.c at the
   member; all refused (fail closed); the backstop has a test only for a list.
3. Note (invariant 7): a switch case holding an item 11 call (through a holder) is refused with "a declaration in the
   body of a switch that this case label jumps over" (the reader-made local) (S/q5_if2.c:25); fail closed; the base
   does the same for a node variable.
4. Note (texts): several refusals still say "list or tree" for a node of a mutual cycle ("a structure by value that
   holds a list or a tree", global/local-object forms, "closed over a structure that holds a list or a tree", the
   marked-leaf texts at encode.cpp:36245 and the atom backstop; encode.cpp:27800 the loop rule, unseen on a cycle);
   every row new in Part C uses the right noun.
5. Note: the termination row names the callee's parameter (`ping(other, i)`: "the nodes `f` owns may not get fewer",
   S/q4_swap.c:10): as the record words it; odd with swapped arguments of two predicates.
6. Note (limits met; all fail closed): a loop over a node list that calls into the recursion cycle reports
   `termination` (the iterative items_dispose calling folder_dispose(i->sub), S/q4_loop.c:10); a loop using a holder
   declared outside it refused (record 0070 item 11); `(*s).root`, `s[0].root` refused; a holder below another
   holder refused at the site; a call with an instance in an `if` condition refused; a backward goto refused.
7. Note: check.cpp:1652-1657 (is_node(st) == node_links(st).empty()) cannot fire; vir::is_node is a fresh walk per
   call (cost only).
8. Note (process): the edg-backend's report-3 proofs were on c2; re-run on c3 with the same results. Four new negatives
   changed after their first run (holder_dispose_twice permission -> lifetime @ L35; shelf_store_unset + leak @ L56;
   items_dispose_unheld and shelf_entries_leak reshaped): list in the status (question 160).
9. Note: cerastes-vir-selftest takes any first argument as its output directory (`--help` wrote 8628 files).

## Answers
Q1: no loop (seen sets; depth bound); cycles of 2, 3, 5 and both declaration orders terminate; every refusal held;
the whole regeneration with c3 left none missing. Q2: guarded as its own (bodies, empty instances PL_item(null) /
PL_folder(null) per link, held/liveness/store rows of the link's predicate; sibling row only within one predicate,
also through a typedef; pair row between PL_folder and PL_item; a leak row per node predicate per method); no sibling
row between different predicates is sound (tokens; the conversions that could alias are refused: S/q2_alias*.c), by
reasoning; heap rings and shallow frees fail. Q3: user predicates kept out (S/q3_a..d.c; getters refused). Q4: no
call meets the check without descending (S/q4_swap.c, q4_foldback.c, q4_other.c report termination; a user instance
or none in a cycle: missing_decreases); well-founded by the Silver source read. Q5: C's order kept (read, fold on
demand, call, store row, store); no name collision (S/q5f_e.c); seven planted faults reported (S/q5_bad.c). Q7:
vacuity 68/68 at function starts, branches and loop bodies of eight positives, S/q7_links.c 14/14, S/q5_ok.c 5/5.
Q8: regen with c3 vs base 9638 identical, 0 differences, 118 new; rejections --base with c3: 3361 runs, 5294 lines,
no mismatch, only the retired pin removed, 11 new files; self-test 4314 + 1025; the macro_site refactor equivalent
(the maps identical); no inhale/assume in new Viper.

## Not run
run_tests.py, mutate.py, viper_mutate.py, lint_viper.py, the s59 smoke files, check.sh; item 1, the lint, the
working tree after SNAP not audited; probes in one mode each.
