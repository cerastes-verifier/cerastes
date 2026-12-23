# test-mutator-c report 2 (M4.7 s4): the four missing pins

**Outcome.** Four `rejected` pins added to `$S/part-d-tests/pred/tests/memory/negative/`; run alone, 8 passed, 0 failed (C23 and C++20) [R: `test-mutator-c/run6.log`, side722's 22:23 binary]. pred/ is now 61 files (16 positives, 45 negatives); headers ok. str/ not run; waiting for your word, edg-backend-d's binary and its programs' names.

| file (twin) | expect | what refuses [R: probe output] |
|---|---|---|
| `fnptr_node_reject_array.c` (`fnptr_node_list.c`) | `unsupported_annotation` @ link, `unsupported_declaration` @ member | node rule ("an array", 0073 item 1) and the array reader ("M4.7, not built yet", item 10): **Part R will change this pin** |
| `fnptr_node_reject_nested.c` (same) | `unsupported_annotation` @ link | node rule ("a structure by value"): it refuses any structure by value, so the pin does not depend on the callback inside |
| `fnptr_node_reject_const.c` (same) | `unsupported_declaration` @ member | the `const`-member rule (S15), not a node rule: no report at the link |
| `fnptr_pred_reject_clause_star.c` (`fnptr_pred_clause_forms.c`) | `cerastes-predicate` @ predicate | `(*h).cb != NULL` |

Two of my expects were corrected after the probe (array: the second report; const: tag and line). Generator: `test-mutator-c/gen_pred4.py`. No process of mine is left.
