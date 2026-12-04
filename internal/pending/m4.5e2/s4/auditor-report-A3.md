# Audit A3 (M4.5e2 session 4): record 0067's G/R classification of lint_viper.py
(Saved by the orchestrator from the auditor's hand-back. Auditor's scratch: the session scratchpad, scan.py, instr.py,
mut.py, instr_full.txt.) File: lint_viper.py md5 833441c5..., kept Viper build/m4.5e2/s4/regen.

VERDICT: the classification is NOT safe to freeze as written. It classifies by function and by caller; the R helpers
are also the only gate on quantifiers in three assumed positions, so a per-helper freeze would turn refusals of
assumed quantifiers into warnings. Fix: key on the judged line's position, not on the helper (B).

Reproduced: 387 top-level functions (ast), 99 by grep, 125 table rows, 85 G / 40 R / 19 u; every table line number
matches; every add(/fail(/add_witness(/problems.append site sits in 63 top-level functions, all in the table;
instrumented the 40 R functions and the mixed helpers over all 8,052 kept .vpr recording declaration kind and clause
keyword of each judged line; 13 in-memory mutants of assumed clauses. Corpus facts: no __wf method is ever called;
288 bodyless `// cerastes:trusted-contract` user methods hold a forall; in a 1-in-10 sample, 131 of 248 bodied f_
methods with a quantified requires have no call in their unit. Not run: test_lint_viper.py, Silicon, build/cerastes.

## A. Findings
| # | Function(s) | Line | Table | Auditor | Severity |
| 1 | R helpers reached on requires of f__wf methods | below | R | G there | blocking |
| 2 | R helpers and R sides of split lines on clauses of bodyless trusted user methods | below | R / G-split-R | G there | blocking |
| 3 | quantified global facts and struct layout rows in any method's requires | below | R | G | blocking |
| 4 | lint_integer_range_consistency | 11791 | R u | G | blocking |
| 5 | wf_assert_verdict | 9602 | R u | G | blocking |
| 6 | struct_wf_member_array_row | 7636 | not in the 125 | G | should fix |
| 7 | requires rows of bodied methods | 10716-10810 | R | G, or owner's ruling | should fix |
| 8 | loop_prior_verdict | 9137 | R | G | should fix |
| 9 | lint_duplicate_quantified_clauses | 11815 | R | G in assumed clauses | should fix |
| 10 | lint_scope_exits | 5392 | R | R, gap in item 2 | note |
| 11 | lint_marked_kept_rows | 4820 | R | R bodied, G bodyless ensures | note |
1. f__wf requires (assumed, never checked): helper calls on requires lines of __wf methods: block_row_problem 8607 (287),
   range_lens_problem 7468 (287), gb_matrix_row_problem 6717 (447), gb_sarr_row_problem 6843 (497),
   matrix_member_block_flat_problem 6898 (497), member_matrix_row_problem 6916 (497), member_sarr_row_problem 6980 (497),
   struct_lens_conjuncts_problem 7478 (254); lint_contract_length_counts 11664 fires there too (M2b); lint_offset_loops
   8162 reads the __wf method. Mutants refused only by these: M1a-d (array_rows_struct_elem_seq_distinct.c.c++20.vpr:471,
   472: a quantified length fact 4->400, range 2->3; _lint_globals_rows silent); M2a-c
   (array_rows_struct_elem_member_invariant.c.c23.vpr:699: a pointer formal's struct layout row, count changed or guard true).
2. Bodyless trusted user methods (ensures assumed at every call), e.g. pointer_arithmetic_contract_error.c.c++20.vpr:104-130
   ("declared here, defined in another unit"): range_atom_row_problem 8249 (260), offset_row_problem 7910 (260),
   index_row_problem 6215 (70), block_row_problem (56), gb_*/member_* (58 each), _matrix_cons_problem 6872 (8),
   block_clause_problem 7552 (4), struct_lens_conjuncts_problem (6), quantifier_problem(q, None) with _guard_problem and
   loop_prior_verdict via contract_line_verdict (8), app_guard_quantifier_problem 9890 (2). Mutants refused by exactly one
   problem: M3a-d (same file :124/:126/:127: element type range narrowed to 127; permission range widened by one;
   initialized-flag row widened; flag row started at slot 0; range_atom_row_problem's why); M4a
   (forall_trusted_decl.c.c++20.vpr:127: the binder's type range dropped, refused only by quantifier_problem(q, None), the
   side the table calls R); M4b (the user's own range guard dropped: accepted; no rule reads the C contract; listed only).
3. Encoder-supplied facts in requires (`requires forall k :: { loc(GB_g(), k) } ... ==> len(member(...)) == N`, a pointer
   formal's struct layout row): assumed in every body, proved at a call only from the caller's own assumed copy; same
   kind as the first-requires global facts _lint_globals_rows pins as G (2458-2466); judged only by gb_sarr_row_problem,
   gb_matrix_row_problem, block_row_problem + range_lens_problem, member_*, struct_lens_conjuncts_problem,
   lint_contract_length_counts, and lint_block_length_facts (7208), lint_index_length_facts (6328). Evidence M1, M2.
4. lint_integer_range_consistency reads every line incl. program_start and trusted ensures; the only tie of an
   enumeration field's type range across the unit; type ranges are G.
5. wf_assert_verdict: the only quantifier_problem call with ghosts set (9612) is inside it; the table makes it R while
   calling the ghosts-set side G: contradiction. On the merits G (PRIOR ==> CONCLUSION; the prior's quantifiers are
   hypotheses).
6. struct_wf_member_array_row returns problem text (7656, 7658, 7662) added at 10743 and passed on by
   wf_store_assert_problem (7689): unclassified. M2c is refused by its text alone.
7. requires of bodied methods: assumed in the body, checked only where the unit holds a call (over half the sampled
   methods have none). Record's R list does not separate requires from ensures: owner's ruling; fail-closed choice G.
8. loop_prior_verdict judges quantifiers in the prior (hypothesis) of an obligation invariant or framing assert; a wrong
   prior weakens the obligation; item 2 has no mutant that strengthens a prior; reached only via contract_line_verdict (G).
9. lint_duplicate_quantified_clauses: a doubled full-permission row in a requires or a bodyless ensures makes the
   assumed state inconsistent (struct_row's reason, 1335).
10. lint_scope_exits: a dropped exhale is not a proof obligation; item 2's mutant classes have no "exhale dropped": add
    it to viper_mutate.py or the rule has no replacement.
11. lint_marked_kept_rows reads ensures of any method; corpus has kept rows only in bodied methods; in a bodyless ensures
    an untied row would be an assumed flag fact; the position key covers it.
Nothing found against: lint_not_invalidating_rows, lint_range_length_facts, array_copy_call_problem,
lint_array_copy_calls, lint_body_index_rows, lint_body_global_cells, wf_store_assert_problem, carrier_row_problem,
written_part_*, bound_row_guard_problem, agg_place_problem.

## B. What the freeze must key on
The dispatcher's refusal (10811-10816) is one allow-list line ("`forall` outside the shapes ...") with the helper's why
appended; tagging it R because the why came from an R helper makes the quantifier allow-list advisory for every
requires/ensures line. KEY ON THE JUDGED LINE. A finding may be a warning only if ALL hold:
 1. the line is inside a method WITH A BODY whose name does not end in __wf, and which is not program_start, alloc_*,
    zero_arr_*, copy_arr_* or a view;
 2. the line is an ensures, or a body statement (assert, exhale, invariant, the `if (!(...))` ending row);
 3. the text comes from an R helper or pass.
Everything else stays G: any requires (or, if the owner relaxes finding 7, at least every requires over a GB_* term,
every layout or length-fact row and every type range), every clause of a bodyless method, every line of a __wf method or
pf_ function, the refusal with an empty why, and the old[label], wea_, ending-row and map-entry adds.
Per rule: quantifier_problem: G when ghosts set, and G when the line is a requires, a bodyless clause, or a pf_ clause
(18 calls on pf_ requires); app_guard_quantifier_problem: pf_ body G; the method-clause call at 10054 G for requires and
bodyless; contract_line_verdict: wildcard path G, the rest by position; lint_quantified_rows: by position;
_offset_range_bounds_problem: split as the table says (text added only through range_atom_row_problem 8283; at 9341 and
9428 only `is not None` is tested, refusal text wf_fact_verdict's (G)); range_lens_members: its why also reaches add
through range_lens_problem (7470), struct_lens_conjuncts_problem (7502), lint_range_length_facts (5551),
lint_block_length_facts (7232); M1c refused that way.

## C. Notes U1-U6
U1: G reading of program_start groups right but stops short (finding 3). U3: wf_assert_verdict G (5);
struct_wf_prior_problem G; lint_not_invalidating_rows R. U4: matters: "trusted ones are pinned elsewhere" false for user
trusted declarations (2); lint_contract_length_counts, lint_integer_range_consistency, struct_lens_conjuncts_problem G;
lint_range_length_facts R. U5: R right. U6: G keeps a gate.

## D. Completeness
All 63 sink-holding functions are in the table; one reason-returning function missing: struct_wf_member_array_row
(finding 6). struct_row, leaf_value, _lens_members, _keep_offset_interval reach add only through G functions.

## Not determined
Whether Silicon verifies a wrong program under each mutant (run M1a, M3a, M3b with a use of the widened fact). The bodies
of lint_offset_calls, lint_offset_loops, lint_copy_source_rows, lint_index_length_facts, lint_block_length_facts,
index_row_problem, agg_place_problem, gb_*/member_*, bound_locals, written_part_* not read in full. The 85 G rows not
audited one by one. Finding 7: whether the owner meant requires rows of bodied methods as R.
