# lint_viper.py: classification of the problem-appending functions (record 0067 item 1; M4.5e2 session 4, lint-owner step 1)

Source: scripts/lint_viper.py after the six question-532 patches (md5 833441c5551d773446aa58e9efde4610, 12,844 lines, 387 top-level functions).

**The grep** `grep -n -E '^def (lint_[a-z0-9_]+|[a-z0-9_]+_problems?)\(' scripts/lint_viper.py` finds **99** functions. It misses 26 functions that append a problem or return its text (section B; found by the append/`add`/`fail` idioms and by the callers of the grep's functions). Unit total **125**.

Counts as first written (lint-owner step 1): Section A: G 62, R 37. Section B: G 23, R 3. Total G 85, R 40; unsure (u) 19 (A 16, B 3).

**Counts as CORRECTED by audit A3 and record 0067 item 12 (M4.5e2 session 4, the freeze; lint-owner instance 3): Section A: G 68, R 31 (99 rows). Section B: G 26, R 1 (27 rows). Total 126 rows: G 94, R 32 (audit A5 and record 0067 item 15 (e) moved `struct_lens_conjuncts_problem` and `lint_contract_length_counts`, A3's note U4, to G);** unsure (u) 19 as before (A 16, B 3; the `u` mark stays on the rows that moved to G). The six R to G moves (A3 findings 4, 5, 8, 9, 10 and note U3) and the one added row (`struct_wf_member_array_row`, finding 6) are marked **Corrected** / **Added** in their rows; the record's list of A3's corrections (item 12) has the first five and the added row, and the sixth, `struct_wf_prior_problem` (A3 note U3), is G here as the fail-closed reading (record 0067 item 12 does not list it; it is an `f__wf` row, so the freeze's position test refuses it as well).

## The corrected table as the freeze reads it (`ROW_RULES` in scripts/lint_viper.py)
A finding is a warning only if (a) its line is in a method with a body that is not `__wf`, `program_start`, `alloc_*`, `zero_arr_*`, `copy_arr_*`, a typed view or a trusted method, (b) it is an `ensures` or a body `assert`/`invariant`/ending row (never a `requires`, an `exhale`, a call, an assignment, or a line with a second clause or statement keyword), (c) its text was MARKED by an R function (`row(rule, text)`, or `_row_add` for a pass). The marks:
- passes, every text they add: `lint_marked_kept_rows`, `lint_not_invalidating_rows`, `lint_range_length_facts`, `lint_array_copy_calls`, `lint_copy_source_rows`, `lint_offset_calls`, `lint_offset_loops`, `lint_block_length_facts`, `lint_index_length_facts`, `lint_body_index_rows`, `lint_body_global_cells`;
- helpers whose text the dispatcher `lint_quantified_rows` appends to its allow-list refusal (only a NON-EMPTY marked `why` makes the refusal marked; an empty `why`, the allow-list's own text and the dispatcher's inline texts stay refusals): `range_atom_row_problem`, `offset_row_problem`, `block_row_problem`, `block_clause_problem`, `index_row_problem`, `agg_place_problem`, `carrier_row_problem`, `written_part_kept_problem`, `written_part_row_problem`, `gb_matrix_row_problem`, `gb_sarr_row_problem`, `matrix_member_block_flat_problem`, `member_matrix_row_problem`, `member_sarr_row_problem`, `wf_store_assert_problem`, `bound_row_guard_problem`;
- the split lines of three G rows marked `u` (the table names them; `range_lens_members` is the third: its own texts are R through its R callers, its call of `struct_wf_lens_problem` is G): `quantifier_problem` when `ghosts is None` (a method's own clauses; reached through `contract_line_verdict`), `app_guard_quantifier_problem` for a method's own clause (`classify_quantified_lines`; the `pf_` body path is `pf_body_quantifier_problem`, G), and `_guard_problem` (R);
- R rows with no mark of their own because their text reaches the dispatcher or a pass only through a marked caller: `array_copy_call_problem` (through `lint_array_copy_calls`), `_matrix_cons_problem` (`gb_matrix_row_problem`), `range_lens_problem` (the block/WF row readers; `struct_lens_conjuncts_problem` is G since audit A5), `bound_locals` (`range_atom_row_problem`). `range_lens_members` stays G: its `why` is embedded in the text of an R caller, which is that caller's text.
- G, never marked: everything else, among them `lint_contract_length_counts`, `struct_lens_conjuncts_problem` (audit A5, note U4), `quantifier_tie_problem`, `computed_loc_problem`'s text, `_offset_range_bounds_problem`, `struct_wf_lens_problem` (their text stays unmarked wherever an R function returns it: `g_text`, record 0067 item 15 (c)), `contract_line_verdict`'s `wildcard` path and `loop_prior_verdict`'s texts, `wf_fact_verdict`, `wf_assert_verdict`, `hva_line_problem`, `wea_tie_problem`, `struct_wf_member_array_row`, `struct_wf_prior_problem`, `lint_scope_exits`, `lint_integer_range_consistency`, `lint_duplicate_quantified_clauses`, and the inline rules of `_lint_vpr_once` and of the dispatcher.
- **Question 532's three patch pairs** sit in G functions (this table's Section Notes, U2): the amount rule behind `perm_value_ok` (`lint_perm_locals`, G), the two kept-fact interval rules (`method_atoms`, `_type_range_problem`, `wf_fact_verdict`, `hva_fact_problem`: the assumed `f__wf` facts, G) and the application guard (`loop_clause_scopes`, `app_guard_quantifier_problem`, `pf_body_quantifier_problem`, `classify_quantified_lines`; the `pf_` body path is G, the method-clause call is the R split line, whose text is a warning only at an `ensures` or a body row of a bodied method, never at a `requires`). The two pairs behind G functions stay gates; for the third the lint-owner did not read the patched shape's position in the emitted text, so whether a text of that pair can become a warning is decided by the position test alone (report 5 names it).

## How a function was classified (the rule applied)
- G if it reads or pins anything Silicon ASSUMES or cannot check: the tag/trust-point checks; trusted methods' exact text (`alloc_*`, `zero_arr_*`, `copy_arr_*`, typed views); `program_start`'s trusted `ensures` rows (the `*_global_group` readers); the assumed `requires` facts of `f__wf` methods and the `hva_`/ghost-function shapes; `pf_` function shapes; termination and jumps; ghost state (Perm bounds, Perm locals, heap token, `forperm`, `d_` flags, owner ghosts, `wea_`/`hp_`/`hsl_` locals); the position map and the completeness of the linted set.
- R if it re-derives which CHECKED rows, guards, amounts or groups a construct must produce, in a user method's requires/ensures (checked at the call or at the return), its body asserts/exhales/invariants, call and return rows (at offsets too), kept-flag rows, scope exits, partner sums, bound locals.
- A function with both callers/uses is G (record: "mixed: split or stays G"), unless noted as a split line.
- A helper (`*_problem`, `*_verdict`) takes the class of its callers; one G caller makes it G.
- The freeze (item 3) must tag the problem at its `add` site, not only by function: a G driver (`lint_quantified_rows`, `_lint_vpr_once`) calls R helpers whose `why` it adds. Whatever tags those calls is step 4's work; this table says which helper's text is R.

## Section A: the grep's functions (in file order)
| function | line | class | u | reason |
|---|---|---|---|---|
| `lint_remainders` | 591 | G |  | arithmetic semantics: `%`/`\` Euclidean vs C truncation, constant-mask rewrite; not a row, Silicon verifies whichever operator is written |
| `lint_domain` | 671 | G |  | memory model's `Block` domain and its tag (trust point) |
| `struct_wf_lens_problem` | 785 | G |  | WF_S conjunct as assumed in `program_start`, typed views, allocations (assumed text); also read by the R readers, shared so G |
| `struct_allocation_problem` | 934 | G |  | trusted bodyless `alloc_struct_*`: exact assumed text |
| `lint_allocations` | 1114 | G |  | trusted `alloc_<t>` contract pinned (tag rule) |
| `lint_globals` | 2179 | G |  | driver of `_lint_globals_rows` (program_start's assumed rows, `unique` GB_ decls, global facts) |
| `lint_ghost_amounts` | 2553 | G |  | Perm formal/result bounds and `wildcard` amounts: ghost-state discipline, `wildcard` only where admitted |
| `lint_ghost_refs` | 3045 | G |  | ghost `Ref` snapshots eb_/lb_: ghost-state discipline |
| `lint_perm_locals` | 3199 | G |  | `Perm` locals assigned only snapshots: ghost-state discipline |
| `lint_owner_loop_ghosts` | 3262 | G |  | owner/allocator ghost assignments: owner ghosts |
| `lint_loop_entry_ghosts` | 3302 | G |  | loop-entry ghosts ev_/hs_/dup_/ad_: assigned once, typed: ghost-state discipline |
| `lint_abp_ghosts` | 3461 | G |  | `abp_` ghost Ref locals: ghost-state discipline |
| `lint_carrier_clauses` | 3517 | G |  | an invariant holds the heap token of a block only under its own implication: the heap token |
| `guarded_update_problem` | 3648 | G |  | owner ghost `held_` guarded update: owner ghosts |
| `exemption_term_problem` | 3693 | G |  | leak exemption term of an owner ghost: owner ghosts / token |
| `temp_entry_problem` | 3708 | G |  | `held_<o> := t != null`: owner ghost entry |
| `lint_leaf_carry` | 3771 | G |  | owning leaf's ghost carried over a loop (`hp_` snapshot): owner ghosts |
| `lint_leaf_entry_snapshot` | 3826 | G |  | `hsl_` entry snapshot of a leaf ghost: owner ghosts |
| `lint_exemption_ghosts` | 3921 | G |  | `exm_` Bool locals of the deeper exemption: owner ghosts |
| `lint_owning_global_tags` | 3984 | G |  | `// cerastes:owning-global` tag at program_start: tags and trust points |
| `view_problem` | 4297 | G |  | exact text of a typed view (vlibc/`alloc_*` views): trusted methods' exact text |
| `lint_views` | 4570 | G |  | pins every typed view: trusted text |
| `forperm_exemption_problem` | 4685 | G |  | the exemption of a `forperm` leak row: heap token and forperm |
| `lint_heap_token` | 4720 | G |  | free token, `forperm`: the heap token |
| `lint_marked_kept_rows` | 4820 | R |  | kept-flag rows of a marked closure site (named R in item 1: kept-flag rows); a row of a checked clause |
| `lint_not_invalidating_rows` | 4871 | R | u | the `f__wf` `assert` row of `not_invalidating` (taken implies returned) and its partner: a checked row; partner sum |
| `array_allocation_problem` | 5011 | G |  | trusted `alloc_arr_<t>`/`zero_arr_<t>`: exact assumed text |
| `aggregate_array_problem` | 5147 | G |  | trusted allocation of an array of structures: exact assumed text |
| `lint_array_allocations` | 5331 | G |  | trusted array allocations pinned |
| `lint_scope_exits` | 5392 | G |  | scope-exit completeness (named R in item 1): every way out exhales what the allocation gave **Corrected R to G by A3 finding 10; record 0067 item 11: "exhale dropped" survived 572 of 572, no replacement in the mutation check.** |
| `lint_range_length_facts` | 5534 | R | u | contract rows over the leaves of range elements need their length-facts row: a row tie in checked clauses |
| `array_copy_call_problem` | 5580 | R | u | explicit rows before a call of `copy_arr_<t>`: call rows (the trusted copy's requires are exhaled there) |
| `lint_array_copy_calls` | 5621 | R | u | call sites of `copy_arr_<t>`: call rows |
| `row_array_problem` | 5776 | G |  | trusted `alloc_arr_row_*`/`zero_arr_row_*`: exact assumed text |
| `agg_place_problem` | 6003 | R |  | tie of a local array-of-structures row's leaf key to its allocation: quantified row |
| `index_row_problem` | 6215 | R |  | quantified row with a bound variable per index step: quantified rows |
| `lint_index_length_facts` | 6328 | R |  | index rows tied to the clause's length facts: quantified rows |
| `gb_matrix_row_problem` | 6717 | R |  | contract row over a global matrix's block term: global group row of a method clause |
| `gb_sarr_row_problem` | 6843 | R |  | contract row over an array leaf of a global array of structures: global group row |
| `_matrix_cons_problem` | 6872 | R |  | consequent of a matrix contract row (acc/flag/type range): row rule |
| `matrix_member_block_flat_problem` | 6898 | R |  | row over the block of a matrix member: member group row |
| `member_matrix_row_problem` | 6916 | R |  | contract row over a matrix member: member group row |
| `member_sarr_row_problem` | 6980 | R |  | contract row over an array leaf of the elements of a member array: member group row |
| `lint_block_length_facts` | 7208 | R |  | block-term rows tied to length facts: quantified rows |
| `range_lens_problem` | 7468 | R |  | length facts of a range atom over structures (called from R readers only): row rule |
| `struct_lens_conjuncts_problem` | 7478 | G |  | **Corrected after audit A5 (record 0067 item 15 (e), A3's note U4): G.** was R: guarded length facts of a pointer value in row clauses; callers are the block/WF row readers only (not views/program_start, which use `struct_wf_lens_problem`) |
| `block_clause_problem` | 7552 | R |  | an `owns_block`/`owns` site's whole part written as a conjunction in requires/ensures: row rule |
| `wf_store_assert_problem` | 7667 | R |  | the check a body store of a structure pointer makes (`V != null ==> ... ROW`): a body `assert` row |
| `struct_wf_prior_problem` | 7713 | G | u | `assert PRIOR ==> CONCLUSION` of an `f__wf` method holding the WF row: a checked row of `f__wf` **Corrected R to G by A3 note U3 (not in record 0067 item 12's list; G here as the fail-closed reading: the prior of an `f__wf` obligation, and the freeze keeps it out of `ROW_RULES`).** |
| `_offset_range_bounds_problem` | 7838 | G |  | bounds of a row over an offset atom; shared by `range_atom_row_problem` (R) and `_keep_offset_interval` (the assumed keep facts of `f__wf`, G), so G |
| `offset_row_problem` | 7910 | R |  | rules over the range rows at an offset (P2..): requires/ensures rows at offsets (item 1: rows at offsets too) |
| `lint_offset_calls` | 7973 | R |  | call rows at an offset: shape row, amounts, partner sums (item 1: call rows at offsets too) |
| `lint_offset_loops` | 8162 | R |  | body rows of a function with an offset atom: entry rows, loop conjuncts, back-edge rows |
| `range_atom_row_problem` | 8249 | R |  | quantified requires/ensures/assert row of a range atom: range rows |
| `lint_copy_source_rows` | 8564 | R |  | ONE row over the block of an element-copy-bound local: rows of a body |
| `block_row_problem` | 8607 | R |  | quantified row over a block term of an array atom: quantified rows |
| `quantifier_problem` | 8929 | G | u | shape of a user quantifier of item 11: called with `ghosts=None` for a method's own clauses (R) and with the ghosts of an `f__wf` method (assumed facts, G); mixed so G. SPLIT LINE: the `ghosts` argument |
| `quantifier_tie_problem` | 8986 | G | u | binder/index tie of a user quantifier; only reached through `quantifier_problem` (mixed), so G |
| `computed_loc_problem` | 9076 | G | u | `loc(B, e)` with a computed index in a user quantifier; only through `quantifier_problem`, so G |
| `wildcard_row_problem` | 9100 | G |  | item 10's marked `acc(.., wildcard)` row: `wildcard` only where admitted |
| `_guard_problem` | 9125 | R |  | the guard of a quantified `assert`/clause reads no heap, no permission: guard of a row (only called by `contract_line_verdict`) |
| `_plain_condition_problem` | 9207 | G |  | plain-condition test used for the guard of an ASSUMED fact (`wf_fact_verdict`, `wf_assert_verdict`) |
| `_type_range_problem` | 9383 | G |  | type range of an application ghost in an assumed `f__wf` fact |
| `lint_ghost_domain` | 9683 | G |  | ghost domains `domain-ok 0061`: domain/trust point |
| `hva_function_problem` | 9734 | G |  | shape of the `hva_` application ghost functions: ghost functions assumed in `f__wf` |
| `lint_ghost_domain_use` | 9749 | G |  | one domain per `f__wf` method, ghost functions used only there |
| `app_guard_quantifier_problem` | 9890 | G | u | application guard quantifier: called for `pf_` bodies via `pf_body_quantifier_problem` (a `pf_` function shape, G) and for method requires/ensures/assert/invariant (R); mixed so G. SPLIT LINE: the call in `classify_quantified_lines` for a method (not a `pf_` body) |
| `pf_body_quantifier_problem` | 9936 | G |  | body line of a `pf_` function: pf_ function shape |
| `wea_tie_problem` | 10157 | G | u | a flag row's `wea_` snapshot guard: ghost snapshot discipline of the guard; called from `carrier_row_problem` and the dispatcher |
| `carrier_row_problem` | 10178 | R |  | an invariant row of a written site's/owner's array part in a loop: loop conjuncts of array places |
| `bound_row_guard_problem` | 10214 | R |  | a marked row over a bound local stands under the `if (G)` of its binding: guard of a row |
| `written_part_kept_problem` | 10334 | R |  | values-kept invariant of a written part: loop conjunct of an array place |
| `written_part_row_problem` | 10356 | R |  | entry/back-edge rows of a written part: loop rows |
| `lint_quantified_rows` | 10396 | G | u | dispatcher (443 lines): where `forall`/`old[label]` may stand (allow-list incl. assumed positions), `wea_`, f__wf lines, marks, map entries, AND the R verdicts of the row rules; mixed so G. SPLIT LINE: the call sites of the R helpers (each `why` from `range_atom_row_problem`, `offset_row_problem`, `block_row_problem`, `block_clause_problem`, `index_row_problem`, `agg_place_problem`, `carrier_row_problem`, `written_part_*`, `gb_*`/`member_*` row problems, `wf_store_assert_problem`, `struct_wf_prior_problem`) would be tagged R at the `add` |
| `lint_inert_functions` | 10991 | G |  | top-level functions outside prelude/`pf_`: function shapes |
| `lint_pf_wf_methods` | 11010 | G |  | every `pf_` function has its `__wf` method: pf_ function shape |
| `lint_pf_result_tags` | 11020 | G |  | `pf_` result range tag: pf_ function shape (assumed fact (i)) |
| `lint_prelude_closure` | 11030 | G |  | prelude functions apply only prelude functions, no cycle: function shape/termination |
| `lint_prelude_decreases` | 11067 | G |  | empty `decreases` on prelude functions: termination |
| `pf_requires_problems` | 11082 | G |  | `requires` of a `pf_` function (form Min): pf_ function shapes |
| `lint_pf_requires` | 11202 | G |  | reports `pf_requires_problems` |
| `lint_pure_functions` | 11211 | G |  | `pf_` function shape: bodied, one `decreases`, no acc/perm/old/inhale in ensures/body |
| `lint_pf_applications` | 11295 | G |  | where an application of a `pf_` function may stand: pf_ function shape |
| `hva_fact_problem` | 11394 | G |  | assumed facts (i)-(iii) of an `f__wf` method: hva_ facts |
| `hva_line_problem` | 11555 | G |  | line of an `f__wf` method applying an `hva_` ghost: requires are the assumed facts (G); mixed with its asserts, so G |
| `lint_pf_rows` | 11571 | G |  | map rows of a `pf_` function (categories, error ids): the position map |
| `lint_contract_length_counts` | 11664 | G |  | **Corrected after audit A5 (record 0067 item 15 (e), A3's note U4): G.** was R: a contract's `len(member(.,k)) == N` is a (k, N) of a pinned allocation: contract fact (checked at call/return) |
| `lint_body_index_rows` | 11706 | R |  | index rows of a loop invariant/marked assert/exhale tied to the method's length facts: body rows |
| `lint_body_global_cells` | 11763 | R |  | a body row's cell of an array global is of the array's own field: body rows |
| `lint_integer_range_consistency` | 11791 | G | u | one range per integer field across the unit: type-range text of contract rows (checked at call/return); G if the range text is also read as an assumed type fact **Corrected R to G by A3 finding 4: the only tie of an enumeration field's type range across the unit, and it reads program_start and trusted ensures; type ranges are G.** |
| `lint_duplicate_quantified_clauses` | 11815 | G |  | a method states each quantified row once (auditor's mutant A5): row completeness **Corrected R to G by A3 finding 9: a doubled full-permission row in a requires or a bodyless ensures makes the assumed state inconsistent.** |
| `lint_struct_witness` | 11946 | G | u | type-witness comment well formed: feeds the table selection that clears program_start's G groups (`_lint_vpr_variants`); stays G until R rules alone read it |
| `lint_witness_needs` | 12073 | G | u | a group that reads a structure table has its witness entry: same reason, and it runs the ablated lints |
| `lint_vpr` | 12177 | G |  | driver: `_lint_vpr_variants` plus the witness rules |
| `lint_termination_clauses` | 12500 | G |  | every method/while has a `decreases`; `decreases _` only on trusted: termination |
| `lint_jumps` | 12542 | G |  | backward goto, labels with invariants: jumps |
| `lint_flags` | 12601 | G |  | uninitialized flags `d_<name>` set only by the write: ghost-state discipline |
| `lint_directory` | 12753 | G |  | manifest/run-id/empty set/unlinted file: completeness of what is linted (gate harness) |
| `lint_file` | 12793 | G |  | reads one file's `.vpr` and `.vpr.map`: gate harness |

## Section B: functions outside the grep that append a problem or return its text (in file order)
(`classify_quantified_lines`, `loop_prior_verdict`, `contract_line_verdict`, `wf_fact_verdict`, `wf_assert_verdict` return verdicts that `lint_quantified_rows` adds; `*_global_group`, `aggregate_member_rows`, `matrix_member_rows`, `bound_locals`, `wea_snapshots`, `tagged_axiom_lines`, `parse_map`, `_lint_globals_rows` report through a `fail`/`add`/`problems` local; `_lint_vpr_once` holds inline rules.)

| function | line | class | u | reason |
|---|---|---|---|---|
| `parse_map` | 425 | G |  | position map format (7/8 fields, line>=1): invariant 7 |
| `tagged_axiom_lines` | 699 | G |  | accepted axioms: exactly Block's four with tags: trust point |
| `aggregate_member_rows` | 831 | G |  | rows of an array-of-structures member in `alloc_struct_*`: trusted text |
| `matrix_member_rows` | 897 | G |  | rows of a matrix member in `alloc_struct_*`: trusted text |
| `array_global_group` | 1470 | G |  | `program_start` row group of an array global: the trusted method's ensures (assumed) |
| `aggregate_global_group` | 1667 | G |  | `program_start` group of an array of structures (assumed ensures) |
| `sarr_global_group` | 1833 | G |  | `program_start` group of an array of structures with a scalar array member (assumed) |
| `member_sarr_global_group` | 2015 | G |  | `program_start` group of a member array of structures (assumed) |
| `_lint_globals_rows` | 2188 | G |  | `unique GB_` declarations, one `program_start`, its rows and the global facts of every method: assumed facts |
| `agg_lens_nested_parts` | 5113 | G |  | length facts of a trusted `alloc_arr_<E>` |
| `row_array_spelling` | 5664 | G |  | name of a trusted `alloc_arr_row_*`/`zero_arr_row_*` |
| `canonical_binders` | 5738 | G |  | binder check of trusted allocation rows (`aggregate_member_rows`, `matrix_member_rows`, `row_array_problem`): trusted text |
| `canonical_inner_binder` | 5757 | G |  | same, trusted `alloc_arr_row_*` |
| `matrix_global_group` | 6445 | G |  | `program_start` group of a global matrix (assumed) |
| `matrix_member_global_group` | 6576 | G |  | `program_start` group of a structure global's matrix member (assumed) |
| `range_lens_members` | 7330 | G | u | **A SPLIT LINE (audit A5r, issue 4; record 0067 item 14):** its own texts are R through its R callers (`lint_range_length_facts`, `range_atom_row_problem`, `block_row_problem`: a wrong length fact on a range atom is a warning at a checked position), its call of `struct_wf_lens_problem` is G (`g_text`: that text stays a refusal wherever it is returned); used by `program_start`/allocation readers (G, position test refuses them) and row readers |
| `struct_wf_member_array_row` | 7636 | G |  | **Added by audit A3 (finding 6; missing from the 125).** Returns problem text (7656, 7658, 7662) that `lint_quantified_rows` adds and `wf_store_assert_problem` passes on: the well-formedness row of a pointer to a structure with an array member of structures (`P != null ==> ... ROW`), assumed in a `requires` and in `f__wf`; M2c is refused by its text alone. G, so no `row` marks its text and the freeze never makes it a warning |
| `bound_locals` | 8436 | R |  | the bound-local grammar (named R in item 1): `Ref` locals assigned `loc(B, j)` |
| `loop_prior_verdict` | 9137 | G |  | a loop invariant/assert `PRIOR ==> CONCLUSION` with earlier invariants as quantifier conjuncts: loop rows (calls `quantifier_problem(q, None)` only) **Corrected R to G by A3 finding 8: judges quantifiers in the prior (a hypothesis) of an obligation invariant or framing assert; a wrong prior weakens the obligation.** |
| `contract_line_verdict` | 9182 | G | u | verdict for a method's own quantified line: includes the marked `wildcard` row (admitted wildcard) with the R row rules; mixed so G |
| `wf_fact_verdict` | 9433 | G |  | assumed `requires` facts of an `f__wf` method: type ranges, ties, keep facts |
| `wf_assert_verdict` | 9602 | G | u | the `assert` of an `f__wf` method with a user binder: a checked row (R by item 1's letter); G if the auditor reads the f__wf discharge as part of the assumed-fact machinery **Corrected R to G by A3 finding 5: the only `quantifier_problem` call with ghosts set; PRIOR ==> CONCLUSION, the prior's quantifiers are hypotheses.** |
| `classify_quantified_lines` | 9982 | G |  | records verdicts for every quantified line incl. `f__wf` requires, `hva_`, `pf_` bodies; mixed so G |
| `wea_snapshots` | 10112 | G |  | `wea_` Bool locals assigned `true` and once the flags: ghost-state discipline |
| `_lint_vpr_variants` | 12201 | G |  | combines per-table runs by tied group and CLEARS problems (can drop a G finding of `program_start`) |
| `_lint_vpr_once` | 12293 | G |  | driver with inline G rules: inhale/assume tags, import, domain, bodyless function/method, axiom, `new(`, one check per line, call alone, map entry per check line, error ids, `forperm` category, entries past EOF; calls every pass above |
| `read_manifest` | 12727 | G |  | MANIFEST format and run id: completeness of the linted set |

## Not in the unit (checked, no problem appended)
`main`, `verify_tests_expect_viper` (reads the tree), `split_source`, `declarations`, `norm_viper`, and the pure parsers and predicates (`*_ok`, `*_shapes`, `parse_*`, `_split_*`): they return values, sets or booleans, never problem text. `parse_index_row` and `canonical_binders`' relatives return "why not" parse results only to the callers listed above (`parse_index_row` is a parser: R readers only, not listed).

## Questions and unsure rows (for audit A3)
1. **U1, the one real conflict in the record.** Item 1's R list says "global and member groups read against structure tables and the type witness"; its G list says "`program_start`'s assumed facts" and the task says no quantifier in an assumed position may be R. `program_start` is a trusted bodyless method, so its `ensures` rows are assumed: I made the six `*_global_group` readers, `aggregate_member_rows`, `matrix_member_rows` G, and `lint_struct_witness`, `lint_witness_needs`, `_lint_vpr_variants` G (the per-table runs clear problems of `program_start` groups; the witness picks the run). The R reading of "global and member groups" I applied to the rows of a METHOD's requires/ensures over a global/member block (`gb_*`, `member_*`, `block_row_problem`, ...). Fail closed: G. If the owner meant the `program_start` groups as R, say so; the freeze would then lose the table machinery's gate.
2. **U2, mixed shared rules:** `quantifier_problem` (split line: `ghosts is None` is R), `app_guard_quantifier_problem` (split: the `pf_` body path via `pf_body_quantifier_problem` is G, a method clause is R), `lint_quantified_rows`, `contract_line_verdict`, `classify_quantified_lines`, `_offset_range_bounds_problem` (shared with `_keep_offset_interval`, the assumed keep facts). All stay G, with the split line named; the freeze would have to tag the `add` sites. The three question-532 patch pairs touch (by hunk position): the amount rule (`_range_amount_inner`, `_site_amount_inner`, `_struct_range_minimum_ok`, `_offset_amount_windows`; these are boolean helpers behind `perm_value_ok`, whose problem text is appended by `lint_perm_locals`, G: a `Perm` local is assigned only a snapshot), the two kept-fact interval rules (`method_atoms`, `_type_range_problem`, `wf_fact_verdict`, `hva_fact_problem`: the assumed facts of `f__wf` methods, G) and the application guard (`loop_clause_scopes`, `app_guard_quantifier_problem`, `pf_body_quantifier_problem`, `classify_quantified_lines`: mixed, G). So by this classification all three patched rules are G, not R as item 6 presumed: they admit a new shape in G rules, which audit A1L is reading. (The amount helpers and `method_atoms`, `loop_clause_scopes`, `call_row_site_counts` are not problem-appending functions, so they have no row in the table.)
3. **U3, `f__wf` asserts:** `wf_assert_verdict`, `struct_wf_prior_problem`, `lint_not_invalidating_rows` judge `assert` rows of an `f__wf` method (checked rows) and are R by the letter; the `f__wf` methods are the discharge of the facts they assume. If the auditor reads these asserts as part of the assumed-fact machinery they are G (3 functions).
4. **U4, contract facts that look like assumptions:** `lint_contract_length_counts`, `lint_range_length_facts`, `lint_integer_range_consistency`, `struct_lens_conjuncts_problem` state facts/ranges in requires/ensures: R because Silicon checks them at the call or the return of the other side; they would be G where a method with no caller or a trusted method states them (trusted ones are pinned elsewhere).
5. **U5, `lint_array_copy_calls`/`array_copy_call_problem`:** explicit rows before a call of the trusted `copy_arr_<t>`; Silicon exhales the trusted copy's `requires` at the call anyway, so a dropped row is caught by Silicon unless the row also stands for a weaker obligation. R.
6. **U6, `wea_tie_problem`, `wea_snapshots`:** the `wea_` snapshot locals are ghost state (G); their use in a flag row's guard (`wea_tie_problem`) is a row guard (R) but it is only called by `carrier_row_problem` and the dispatcher; I put it G with `wea_snapshots` (a guard that names a ghost the lint must have vetted).
7. **Orchestration that CLEARS problems:** `_lint_vpr_variants` can remove a finding; it is G for that reason.

