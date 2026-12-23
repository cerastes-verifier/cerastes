# test-mutator, report 3 (M5b s1b): the forms of the audit's finding 2

Reports 1 and 2 are unchanged.

## Outcome

4 more tests, all pass on the new build through `run_tests.py -j 4` (24 passed, 0 failed, native-ok with clang and GCC included).
`--check-headers` is green (11351 headers). The two new must-fail `prefix_contract_*` files are reported **verified** by S16's build.

| File | Modes | Expects | New build | S16 build |
|---|---|---|---|---|
| `tests/annotations/negative/prefix_contract_later_declarator_body.c` (`t5b.c`) | c23, c++20 | `cerastes-contract_not_after_parameters @ L14` twice | as expected | **verified** (2 functions), both modes |
| `tests/annotations/negative/prefix_contract_later_declarator_typedef.c` (`m8.c`) | c23, c++20 | `attr_redeclaration_mismatch @ L16` (EDG #3607) | as expected | **verified**, both modes |
| `tests/memory/contract_leading_all_declared.c` (`b5.c`, the accepted side) | c23, c++20 | verified | verified | verified, both modes |
| `tests/memory/negative/contract_leading_all_declared_requires.c` | c23, c++20 | `precondition @ L20` (the call of `bb`) | as expected | the same `precondition` |

- **(b) uses `m8.c`'s shape**, so the diagnostic is EDG's #3607, not the position rule: `bb` gets the leading contract, which its earlier
  `ensures(1)` declaration does not have. `m7.c`'s shape (`bb` not declared before) is refused by both builds per the audit, so it
  would not show the hole.
- (c) verifies on both builds: it pins that the accepted path still gives each function its contract, not the defect.
- (a) and (b) name the new accepted test as their `twin:`.

## Not done

- The audit's form (d), a variable or a function pointer later in the list (#1835): not asked for.
- The C++ spellings of these four: `.c` in both modes, as asked.

Paths are from the worktree root `/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m5b`. I staged and committed nothing.
