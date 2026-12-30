# test-mutator-V, instance 1: lane V, the VeriFast differential

## Verdict
- Ports (26 over 23 originals): 23 verify on both; address_of_local.c agrees (VeriFast's three `should_fail` lines are cerastes's three
  `lifetime` errors through the map); cell.c differs by the overflow check (VeriFast verifies it only with -disable_overflow_check);
  functions.c differs by the duplicate name (VeriFast rejects the unmodified file). No other disagreement on a port.
- Twins (87): 15 have no counterpart edit in the original (reasons per twin). Of the other 72, VeriFast fails 71 and verifies 1.
  Of the 71: 33 fail at the counterpart line, 32 more are at the counterpart line by the statement VeriFast was executing (its message
  names the contract clause), 6 fail somewhere else.
- The 7 that differ (classes outside the plan's two; how differential.md names them is yours):
  - verdict (1): memcpy_test_null_zero_count. VeriFast verifies `memcpy(0, 0, 0)`; cerastes refuses it (`permission`): its range atoms
    need a non-null pointer into a live block. cerastes is the stricter one; the port's header already says so.
  - loop contract against loop invariant (3): memcmp_invariant_no_result, memcpy_body_wrong_value, memcpy1_body_wrong_value.
  - the port's own `check(head == NULL)` against VeriFast's leak report (2): stack_dispose_nonempty, reverse_dispose_nonempty.
  - predicate with a value parameter (1, question 548): reverse_push_wrong_value (VeriFast fails at the `close`).
- "Same line" includes "same statement" above. If differential.md wants the message line alone, the figure is 33 of 72: say so there.
- cerastes: 226 runs (113 files, c23 and c++20) on the frozen base, all exactly as their `expect:` lines; none NOT MEASURED.

## Ran
- VeriFast 0fb63506, /home/matt/Documents/verifast/bin/verifast, on copies (checkout not written): every original with its
  testsuite.mysh flags (19 lines; cell, functions, issue310, malloc_block have none), `-prover redux` too where `verifast_both`,
  and with the overflow check on where the line switches it off. functions.c with the ghost names list/nil/cons/length/foreach
  renamed: verifies (69) without the check, fails at 141 with it (the port header's claim, reproduced).
- The twins' counterpart edits, one run each plus one `-json` run for the statement.
- `python3 scripts/run_tests.py --check-headers` after the comment edits: 16591 of 16591 ok.

## Changed (comment lines only; no expect line)
Line maps repaired in tests/memory/verifast/: carrays.c (all entries one port line short), malloc_block.c (all six),
call_in_struct_init.c (three entries named header line 5), struct_assignment.c (seven entries). The other 22 maps hold.

## Not run / limits
- No test run of the suite beyond the 226 runs. The runs read the tree with the repaired comments in place.
- CH2O's table is not lane V's.
- VeriFast stops at its first error; categories are not compared.

## Files (all under build/m4.8/s1/lane-v/)
tables.md (the tables: ports, twins, line maps, limits), originals.{json,log}, functions-renamed.json, twins.{json,log}, cerastes/
(226 outputs). Runner to keep: vf_differential.py, vf_twins.py, linemaps.py, linemaps_sim.py, linemaps_align.py, cerastes_runs.py,
tables_gen.py, twins.lst (`grep -rl '^// twin: tests/memory/verifast/' tests | sort`). Under internal/pending/m4.8/tools/ the
relative path to tests/ is the same depth; vf_differential.py also needs memrun at ../tools/memrun, and cerastes_runs.py names this
session's base-wt/build/env.sh (change ENV there). Run order: vf_differential.py originals (copies the originals into orig/),
functions-renamed.json (made by a one-off snippet: vf_twins.ghost_rename then run_one), vf_twins.py, cerastes_runs.py run, tables_gen.py.

counsel calls: none. No process left running.
