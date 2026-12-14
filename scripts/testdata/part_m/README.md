# part_m: the emitted Viper of the instance-measure cases (M4.5f3 session 4, Part M; record 0074 item 20)

Every file here is the encoder's own output, NO hand edit: the six `partm_*` `.vpr` / `.vpr.map` pairs are the VIR self-test's cases of Part M as `src/vir` lowers them in the frozen build `m1`
(`build/m4.5f3/s4/m1/selftest/`, byte-identical: `cmp` each; `build/m4.5f3/s4/frozen/m1/cerastes-vir-selftest <dir>` writes them).  They are the fixtures of `InstanceMeasureRowTests` (`scripts/test_lint_viper.py`).

The `decreases` line of a method's and of a loop's instance measure `decreases PL(v)` has two map rows: `termination.failed` and, beside it, `predicateinstance.no.access` (Silicon's permission failure on the
measured instance), both with the category `termination` at the measure's C position; a measure that is no instance (an integer) keeps its one row.
Lines the tests use:
- `partm_method_tree_both`: 62 (`tree_dispose`'s measure) and 184 (`tree_both`'s), both with two rows; line 307 the recursive call `f_tree_both__5(...)` of `tree_both`; 411, 419, 427, 436 empty `decreases` lines of `__wf` methods.
- `partm_method_tree_dispose`: 62.  `partm_method_tree_both_swapped`: 63 and 185 (the program of the must-fail case; its Viper has the same rows).
- `partm_loop_nodes_dispose`: 106, a loop's list measure with its two rows.
- `partm_method_integer_measure_one_row` (line 9) and `partm_loop_integer_measure_one_row` (line 15): the twins with an integer measure and one row.
