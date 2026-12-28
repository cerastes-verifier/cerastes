# S15 session 2: every KIND of row of record 0078 items 4 to 6, and the test that fails without it (test-mutator-f)

Method: the frozen `mg` binary's kept Viper; every row of one kind at one position is edited (`test-mutator-f/kinds.py`; test-mutator-b's `group_mutants.py` for the scalar group,
its logs, not run again); Silicon; "fails" = the reports, mapped as the driver maps them, differ from the test's `expect:` lines. Edits of Viper text, not of the encoder. A kill
may be by a positive (it stops verifying, sometimes as an internal check, exit 3) as well as by a twin; each cell names one. Names drop `const_stat_`; `draft:` = `test-mutator-f/drafts/`,
not in the tree; `self:` = a VIR self-test case (`selftest_cases106.inc`).
`lint` = no test notices; the Viper lint refuses the mutant (`lint_check.py`, 3 of 3 files each unless said).

## Group rows (scalar: test-mutator-b's logs; structure and array member: this run)
| row | position | scalar | structure, scalar member | structure, array member |
|---|---|---|---|---|
| value permission | program_start | scalar_read_wrong | struct_global | struct_null_test_address |
| | holder requires | scalar_reads_param_wrong | struct_keep_live | struct_nested_keep_range |
| | holder ensures | scalar_keep | struct_keep_live | struct_nested_keep_range |
| | loop invariant | scalar_loop_store | struct_contract | **draft: struct_array_loop** |
| | assert at return / before a call | lint (note A) | lint (note A) | lint (note A) |
| flag permission | program_start / requires / ensures / invariant / asserts | as value permission | as value permission | as value permission |
| flag | program_start | scalar_read_wrong | struct_global | struct_zero |
| | requires | scalar_reads_param_wrong | struct_keep | struct_nested_keep_range |
| | ensures | scalar_twice_wrong | struct_recursive | struct_header_wrong |
| | invariant | scalar_loop_one_wrong | struct_contract | **draft: struct_array_loop** |
| value | program_start | scalar_reads_param_wrong | struct_global | struct_static_assert.cpp |
| | requires | scalar_reads_param_wrong | struct_keep | struct_nested_keep_range |
| | ensures | scalar_twice_wrong | struct_recursive | struct_header_wrong |
| | invariant | scalar_loop_one_wrong | struct_contract_wrong | **draft: struct_array_loop** |
| liveness (one per block) | program_start | scalar_reads_param_wrong | struct_keep_live_then_call | (block's row) |
| | requires / ensures | scalar_reads_param_wrong / scalar_chain_wrong | struct_keep_live / struct_recursive | |
| | invariant | scalar_loop_call_wrong | struct_loop_call | |
| | assert at return | scalar_keep_live | struct_keep_live | |
| | assert before a call | scalar_keep_live_then_call | struct_keep_live_then_call | |

Only the LAST leaf's (last element's) value row or value permission dropped, at program_start / requires / ensures / invariant: killed at each (struct_global, leaves_fn_wrong, keep,
static_local, keep_live, header_wrong, nested_keep_range, constexpr.cpp, contract, contract_wrong); the last element in an invariant: **draft: struct_array_loop**.

**Note A.** A leaf's value and flag `assert`s at an exit (dropped, or weakened to `write / 4`): no test of 12 per kind (scalar: none of 22), and the lint refuses each. Redundant,
argued and not proved: every atom that takes a leaf's value or flag also takes the block's liveness share, so the liveness `assert` reports `permission` at the same line. That row
has its own kills above (also at `write / 4`), and dropping every row of an exit is killed (keep, keep_live, keep_live_then_call).

## Amounts, duplicates, facts and contract rows
| row | test that fails |
|---|---|
| a member's / element's share raised to `write`, program_start or everywhere | struct_store_member / struct_nested_store_element; scalar: scalar_store (b) |
| the block's liveness share raised to `write` | structure: struct_lend_live_keep, struct_keep_live_then_call; scalar: scalar_lend_member_keep (b had none: the test is newer) |
| the liveness row printed three times (one per leaf) | structure, all four positions: struct_live_1_false; scalar: struct_blocks_false (invariant: scalar_loop_store) |
| facts row, `len(member(..))`: program_start / requires | struct_leaves / struct_keep_live |
| facts row, nested distinctness: program_start / requires | struct_fn_value / lint: none of 17. An assumption: without it a holder can only fail (fail closed) |
| `__wf` value row: both, `post` only, `pre` only | struct_contract_wf_requires_wrong, struct_contract_wf, struct_scale |
| `__wf` value row with a wrong literal (auditor note 4a) | struct_contract_wf_unrelated |

## Case splits (empty `if`; a case distinction, no fact: dropping one is fail closed)
| split | test that fails |
|---|---|
| lend, cell, beside a structure | **self: cstg_lendp_call** only (none of 24 in `tests/`) |
| lend, cell, beside a scalar | none in `tests/` (6) or self-test (5); **draft: scalar_lend_result_member** |
| lend, liveness, beside a structure | struct_lend_live_keep |
| lend, liveness, beside a scalar | none in `tests/` (2); **draft: scalar_lend_live** |
| result, cell | scalar_two_pointers_result, struct_two_pointers_result |
| loop, cell | scalar_two_pointers_loop, struct_two_pointers_loop |
| result or loop, liveness; any `block_of` split | none emitted in any file |

## Snapshot terms (loop) and own amounts (lend): the `- (.. ? (write / 2) : none)` terms of a `const` scalar's or structure's blocks
All are ghost amounts that each exhale checks, so a wrong one can only fail (fail closed); the lint does not read them (0 of 3).
| term dropped | loop snapshot | lend |
|---|---|---|
| liveness, scalar block | scalar_lend_member_keep | alone: none (3); with the value term: scalar_lend_member_keep |
| value and flag, scalar block | scalar_lend_member_keep | alone: none (3); with the liveness term: scalar_lend_member_keep |
| liveness, member (cell leaf) | struct_lend_loop_keep | struct_lend_owns_keep |
| value and flag, member (cell leaf) | struct_lend_loop_keep | alone: none (note B); both: struct_lend_loop_keep |
| a member place's own amount (`p->m`) | struct_lend_loop_keep | value and liveness together: scalar_lend_member_keep; value alone: none (note B) |
| value and flag, array member's block | **self: cstg_beside** (none in `tests/`) | none: 3 self-test cases, value alone; a draft, value and liveness (note C) |

**Note B.** At a lend the amount is the least of value, flag and liveness, and the liveness term carries the same subtraction, so dropping the value terms alone changed nothing in
any program tried (15 in `tests/`, 12 self-test). Argued, not proved.
**Note C.** An array member's cells are quantified chunks, which Silicon adds up with no help (il-analyst-l-c report 1, section 2): [I].

## Drafts for the next session (each verified or failing as its header says, c23 and c++20; positives native-ok with gcc and g++)
| draft (+ `_wrong` twin in `drafts/negative/`) | kills |
|---|---|
| `const_stat_struct_array_loop.c` | an array member's permission, flag and value rows in a loop invariant (no tree test has a loop beside an array member) |
| `const_stat_scalar_lend_result_member.c` | the lend's cell split beside a scalar; also the only `tests/`-style program for the lend's cell split |
| `const_stat_scalar_lend_live.c` | the lend's liveness split beside a scalar |
