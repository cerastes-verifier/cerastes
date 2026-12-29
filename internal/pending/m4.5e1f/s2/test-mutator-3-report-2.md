# test-mutator-3 report 2 (05:32Z): prepared, waiting for S/frozen/p4

## Since report 1 (all under tests/memory; 58 new + 1 changed now)
- element: range_loop_least_element.c is back over PLAIN cells (`const int *p`, `reads(p[k])`), with negative/range_loop_least_element_vacuity.c. On p3 it verifies with the statement (2 `inhale`) in both modes, W's lint_viper.py: 2 files clean; on base `permission` at the loop.
- 4 new pins: whole_block, heap_two_blocks, beside_owned (clause (b), question 1924), long (clause (e)). Each gives `permission` at the loop on base (both modes) and verifies with its keeping calls removed (whole_block, heap_two_blocks on p3; beside_owned, long on base). Twins: heap, heap, while, while.
- Pins texts: const_table names Part Q session 3 (internal/notes/m4.5e1f.md); heap_range says "over the plan's time rule (table T-P)"; two_ranges and cell name clause (b) in its new words.
- Positives against the new clauses (b) and (e): none excluded (each has one atom of the field; keeping calls x loops x chunks <= 2). range_loop_least_return.c unchanged.
- --check-headers: 16500 of 16500 ok.

## Not yet run
p4 (not frozen at 05:31Z): all of S/test-mutator-3/all.txt (59 files) by `S/test-mutator-3/run2.sh p4a p4 6 $(cat all.txt)`; the Viper comparison p3/p4 by scripts/regen_vpr.py --only (no prover); older three and the smoke sweep over any program whose Viper differs from p3. Not run on p3 either: the changed/new pins beside_owned, long, two_blocks (p4's rule), and the reworded pins.
