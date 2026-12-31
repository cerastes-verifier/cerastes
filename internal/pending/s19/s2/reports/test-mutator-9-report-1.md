# test-mutator-9, report 1 (S19 session 2): Part C's tests are in tests/memory

**Outcome: 41 files (18 verified, 23 must-fail), all pass on frozen d1: 149 harness cases passed, 0 failed, both modes where listed, native clang 34 / GCC 34. No must-fail twin verified. Nothing staged or committed.**

Run: `S/tm9/run.sh S/tm9/env-d1.sh d1` (S/tm9/{run-d1.log,times-d1.tsv,files.txt}; generator S/tm9/gen.py).
2 jobs under memrun; 992 s of tool time summed, slowest file 124 s (both modes). `--check-headers`: 16757 of 16757 ok.
Edited: 41 new files and the `memory/` row of tests/README.md. No doc example added.

## Table (names under tests/memory/; `neg/` = negative/; mode both = c23, c++20)
| positive | twin(s), with what they report |
|---|---|
| by_value_cells_member (257 cells through a pointer) | neg/_member_wrong postcondition; neg/by_value_cells_signature 2 x unsupported_type (parameter, result; a function type only read beside them); neg/by_value_cells_uncalled unsupported_type |
| by_value_cells_16 (also a never-called declaration of 256 cells: the boundary) | neg/_16_wrong postcondition |
| by_value_cells_fnptr_member (uncalled) | neg/_fnptr_member_wrong postcondition; neg/by_value_cells_fnptr_call 2 x unsupported_type at the calls (passed, returned) |
| call_cond_index_param (parameter and member) | neg/_wrong 2 x check |
| call_cond_index_two | neg check |
| call_cond_index_loop | neg permission |
| call_cond_index_sibling_before (`one() + gi(..)`) | neg check |
| call_cond_index_order (Audit C m1) | neg check |
| call_cond_index_comma (u1, u3) | neg/_comma_pair 2 x unsequenced |
| call_cond_index_count (t2) | neg precondition |
| call_cond_index_leaf (by-value struct leaf; c23) | neg check |
| call_cond_index_store_clause (audit-c2 y4) | neg unsequenced (y1) |
| call_cond_index_quantifier (Audit C N3) | neg check |
| loop_pointer_passed (also `?:` both arms, comma, `q++`, returned) | neg/_passed_dangling 6 x lifetime |
| loop_pointer_literal (struct literal passed, returned; c23) | neg/_literal_dangling 2 x lifetime |
| loop_pointer_copied (copy, chain, `(t = s)`, assigned inside an expression) | neg/_copied_dangling 6 x lifetime |
| loop_pointer_ordered_copy (counsel's program's form) | neg/_ordered_copy_passed lifetime; neg/loop_pointer_stepped_elsewhere 4 x lifetime (for step, condition, loop and copy under `if`) |
| loop_pointer_structure (B2) | neg/_structure_returned 2 x permission (returned s1, passed s2); neg/_structure_literal_returned permission (s3; c23) |

Variants are merged into one file where a rule had several, to stay near 40.

## Expect lines corrected after a first run
- neg/call_cond_index_loop_wrong: `out-of-bounds` -> `permission` (same line 30): lending an element past the end fails the lend's permission row.
Everything else kept its category; the other first-run failures were my programs (C++ refusals, unused-variable warnings, an `int` overflow in a callee body), fixed in the program.

## Changes to the drafts
- `{0}` became `{}` over structures with array members, so the files run in C++20 too.
- Seen on the way, older limits, fail-closed: in C++20 `(void)k->z;` (member) and `(void)b;` (array) are `unsupported_expression`.
- audit-c2 y1/y4: k7's body is `return w->n == *k ? x : 0;`; the caller is as the audit wrote it.

## What a mutation run would leave alive (by reading; viper_mutate not run)
1. `unbind_gapped_values`: a mutant that never writes the value back, or `reads_state` answering false. Every program I know where an operand changes between binding and call is `unsequenced` anyway, and the fallback for a value that reads memory ends in exit 3, which no expect line pins.
2. `value_cell_reason`'s "cannot all be counted" branch (over 4,096 cells or 64 levels): no file.
3. `loop_written`'s `DoOnce` exclusion: a mutant only adds a well-formedness conjunct; no verdict change expected.
4. `loop_stepped_value`'s Aggregate filter `!points_to_struct`: redundant beside `aggregate()`'s per-leaf filter (it only decides whether the flag is set).
5. Its `Convert` / `ReportAt` cases: no file is aimed at them.

## Not run
The lint over these files, mutants, clang4, the script self-tests (harness unchanged). Counsel calls: none.
