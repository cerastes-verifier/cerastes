# Proof of snapshot c1 (Part C) against the merge (edg-backend-f, 2026-12-25)

**Stands.** No Viper, map or self-test file changes; the rejection corpus differs in exactly the 39 approved test files (tag and line) and 14 files in text only. All [R].

Run over HEAD's (1855e26f1b) own tests with `frozen/c1p` = HEAD + Part C's `src` (snapshot `da169b63e4`, checkout `c1p-wt`; `git diff c1 c1p -- src include` is empty), against `merged/`. Tool: `tools/proof.sh proof-c1 c1p-wt c1p 20`, outputs `proof-c1/`, logs `proof-c1-logs/`.

| | Result |
|---|---|
| (a) regeneration | 16972 programs, 0 missing; `cmpreg.py merged/vpr proof-c1/vpr`: 33944 vs 33944 files, **0 differ**, none only on one side |
| (b) self-test | 5497 + 1717 cases; `cmpreg.py merged/st proof-c1/st`: 10994 vs 10994 files, **0 differ** |
| (c) rejections, raw outputs | 6387 runs, 99 differ (`edg-backend-f/rejcmp.txt`, `sets.py`): 71 runs in tag/line = **exactly the 39 approved files** (the plan's 13, 1522's 26 others; none approved is unchanged, none else changed), outcomes as in `t-f-c.md`; 28 runs in text only, 14 files, each in `t-f-c.md`'s list (below) |
| (c') record over c1's own tests | `rejections.py` in `c1-wt` with `frozen/c1`: rc 0, 6332 runs, 8783 lines; against `merged/rejections.txt`: 83 lines gone, all of the 39 files; 12 lines new, all of new `const_conv_*` rejected tests |

`rejections.py` over HEAD's tests exits 1 and writes no record: 4 of 6387 runs do not parse, each a consequence of an approved flip on a text that 1522 (4) corrects or (2) changes (`fnptr_kconst_reject_drop_const_return.c`, `_member.c`: warning #120-D in a run that now reaches Silicon; `reject_owns_block_const.c`, both modes: "nothing to verify"). Hence (c').

Text only (14 files): `const_array_reject_free_cast.c` (now the read-only address text of 0075 item 11; the column moves to `K`); `reject_contract_qualifier_cond{,_cell}.c` (now the 0037 item 12 text; the column moves to the comparison); `const_array_reject_{owns,reads}_atom.c` ("an explicit atom on a read-only block: M8"); `lit_reject_{conditional_argument,pointer_array,return_conditional,store_through_pointer,struct_member,utf16_local,wide_local}.c` ("a cast of a literal that changes more than `const`"); `reject_owning_field_volatile_pointee.c`, `reject_owning_global_volatile.c` ("a pointer to a `volatile` object or to a row of `const` elements ... record 0078 item 3"). The other lines of `ptr_spec_reject_{elem,range}_forms.c` keep their texts.

Not run: the lint (Part C changes no emitted text: (a), (b)), `run_tests.py` (test-mutator-e's), `test_run_tests.py`, the doc build, `check.sh`.
