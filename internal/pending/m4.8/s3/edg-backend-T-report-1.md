# edg-backend-T, report 1 (items 1 to 3; the proof waits for S/join1)

Verdict: done. Texts and comments only as far as measured; no golden or expect: line under tests/ or doc/ quotes a changed text (no STOP). Patch S/t.patch against fd18dc90ea (8 files, src/ only).

Measured: cerastes-vir-selftest of the edited build: 6402 lowering cases, 2060 rejection cases, 0 problems (S/t-st.log). Sample regeneration (1377 test files, 2248 Viper programs, base frozen/t = fd18dc90ea against the edit, no Silicon): every .vpr identical; 44 .map differ, in the message column only (S/t-sample-cmp.txt; the only other difference is .regen.lock). Not run: the full regeneration and refusals (item 4), the lint, verifier runs, check.sh.

## A7 (old -> new; program)
| Old | New | Where (patched) | Program |
|---|---|---|---|
| `(<pointer>)->k`, `*<pointer>` (source written by a macro) | `(h->q)->k`, `*h->q` | backend/encode.cpp:57357-57380 | S/t-probes/ptr1.c |
| `(&gt.v[0])[1].x`, `forms &(&gt.v[0])[1]` | `gt.v[1].x`, `forms &gt.v[1]` (one-dimensional decays as matrices already were; a structure copy keeps the spelling) | encode.cpp:3742, 57352 | S/t-probes/gt2.c; tests/memory/global_array_struct_folded.c, loop_static_struct_array.c |
| "forms `&p->a`, but `p` may be null ..." | "forms the address of `p->a`, but ..." | vir/lower.cpp:4781 (member_address_text), 22541 | S/t-probes/pa.c |
| "enters this loop / an iteration ... without owning `&c->a`" | "... without owning `c->a`" | lower.cpp:36504 | S/t-probes/pa2.c |
| unsequenced_calls: "C may call either of them first ... so a call that does not return ... write the calls as separate statements" | "C may evaluate either of them first ... so one that does not return ... write them as separate statements" (the whole category: its struct-copy and initializer-list cases are writes) | backend/diagnostics.def:261 | tests/memory/negative/array_struct_reject_more_c.c |
| call_without_contract: "the call to "f" cannot be verified" (also at a conversion or comparison) | ""f" cannot be verified" | diagnostics.def:186 | tests/annotations/negative/config_read_cpp_isascii.cpp |
| function pointer refused: "... specification functions, predicates and ghost code take none" | "... predicates, ghost code and a compound literal of one take none" | encode.cpp:8290 | tests/memory/negative/fnptr_cell_reject_compound_literal.c |
| const_mem_count_bodyless: "Write `L == cerastes_old(L)` for it, or name the block ... or the members" (refuses the clause it recommends: measured, cm2.c/cm3.c) | "Name the block (...) or the members (...) instead, or, where no quantifier takes it, read the entry value `cerastes_old(L)`" | encode.cpp:16943 | tests/memory/negative/const_mem_count_bodyless.c |
| self-test label "the length reads through `s`" | "the length is the term of the string `s`, no read" | viper/selftest_cases120.inc:711 | self-test fqp_inv_string_length_argument |

## Homes (each now M8; was M4.8 unless said)
| Text | backend/encode.cpp | Program (tests/memory/negative/) |
|---|---|---|
| element with a marked member: declaration / pointer / range | 1409 / 3272 / 3296 | array_struct_reject_markers.c / forall_struct_reject_values.c / range_struct_reject_later.c |
| block site beside a list closure / payload / non-node owner | 11910 / 11924 / 11930 | own_list_reject_written_clause_beside_list.c / own_payload_reject_site_ensures_param.c / own_list_reject_sibling_under_site.c |
| two atoms on one parameter: range+cell / range+block | 41113 / 41123 | ptr_spec_reject_elem_forms.c / str_reject_atom_owns_block_beside.c |
| array of owning pointers | 44888 | array_reject_owning_array.c |
| element of a refused array declaration | 46542 | array_rows_param_depth3_reject_struct_elements.c |
| counted allocation: pointers / structures (the second clause "one with ... : M4.8" dropped: all M8) | 51358 / 51363 | reject_malloc_count_pointer.c / heap_struct_array_loop_inv_reject.c |
| owns_block of an element's value | 51818 | reject_owns_block_element_contract.c |
| uninit on aggregates | 55668 | array_struct_reject_markers.c |
| `v[i] = f()` | 57575 | array_struct_reject_more.c |
| owning / ref_to_uninit on an array member | 67013 / 67068 | struct_array_reject_members.c |
| guarded range over matrices (was M4.5e4) | 40832 | array_rows_param_depth3_reject_forms.c |
| depth three: "not built ..., the planning that follows this session decides it" -> "M8, decision 0064 item 13" (NOT a milestone name; a promise that is over; home m8.md "M4.5e4 Array shapes") | 3278, 3301, 27176, 27190 | array_reject_matrix_forms.c |
| vir/check.cpp 3406, 5490, 7352, 7359, 8029 ("a pointer or a structure: M8"), 9725 | backstops behind the encoder's refusals | no test prints them (searched); self-test or none |
| comments | encode.cpp, check.cpp, lower.cpp, selftest_cases38/46/60.inc | stale "M4.5*'s / until parts C and E" comments re-worded to history |

No printed text found that still promises a form that is accepted now.

## Not changed: for M8 or your word
1. A write through a `reads` place: "... the object it points to may have ended" (lower.cpp ~8720, 9160, 9590). The row does not know why the permission is missing. A better text needs either a choice by the contract's atom at the message (printer logic) or one longer text for every write ("..., or it may be held only to read"), which the doc pages quote (tutorial/pointers.adoc:50, 88 and ten more lines): yours. Proposed: M8.
2. "passes `gt.v[0].y` and a range to `gq`" (a leaf named for the argument): needs the argument's text carried into lowering. M8.
3. A function-pointer type printed without its pointer in some refusals: render.cpp's printer. M8. (The "refused array of structures with a callback" text is moot: such an array is accepted, S/t-probes/arr.c.)
4. A pointer with no spelling that is not a load (a macro-written call result) still prints `<pointer>`. M8.
5. Found, not in the list: "write `&h->c->a == old(&h->c->a)`" says `old` where the source writes `cerastes_old`; M4.7's fifth text (`cerastes_old` in a CHECK refused as "a conversion to or from a pointer type"). M8 unless you want them.
6. Internal backstops that still name a Part (lower.cpp ~3400 "Part C3 builds it", check.cpp ~11541, ~13878): no milestone name, left.
7. Not my files: src/vir/vir.h:95 says of arrays "representable, accepted by nothing yet" (stale). Tests: several forall pins say "lifted by M4.5e2" (stale, outside item 3).

## For test-mutator-1
S/t-test-home-list.tsv: 45 test files with line and new home (38 plain M8; S9, question numbers and two to measure as noted). Not listed: "M4.8 session 1" history lines, and ch2o_member_le_same.c, ptr_order_member_trusted.c, ptr_spec_order_members.c ("until M4.8": history). ptr_spec_reject_apply_unindexed_read.c: whether its check form is refused now (question 2208) is by the notes, not measured.

## For the proof
scripts/testdata/*.vpr.map hold old texts ("forms `&p->a`"): captured data, the lint keys on none of the changed texts (its keys are "without owning " and "the permission to read ", both kept). The raw refusal texts will differ in every unsequenced_calls and call_without_contract line besides the homes. S/t-tools/cmpvpr.py BASE NEW lists .vpr/.map differences by message pair. t.patch is against fd18dc90ea: if join1 moved the same lines, it needs applying by hand. S/t-wt holds the edited build.

counsel: not called.
