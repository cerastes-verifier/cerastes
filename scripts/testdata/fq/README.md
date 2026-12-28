# scripts/testdata/fq

Viper the lowering wrote at 104d615009 (record 0082, M4.5e3 session 1), copied unchanged:

- forall_max_index.vpr: tests/memory/forall_max_index.c (C++20): reads that name no binder (`a[r]`, `a[j]`).
- forall_invariant_unframed_read.vpr: tests/memory/negative/forall_invariant_unframed_read.c (C++20): the one literal `false` the lint admits,
  a flag row that both framing runs of its loop assert with the consequent `false`.

Viper the lowering wrote at M4.5e3 session 2 (Part F1a, a quantifier over members of the indexed element), copied from the VIR self-test's cases of the same name (`cerastes-vir-selftest <dir>`,
`fqm_*`); the cases are hand-built VIR, the text is the lowering's:

- leaf_cell.vpr: fqm_cell_frames_leaf; leaf_cross.vpr: fqm_cross_leaves_fail (two classes, two leaves each); leaf_call.vpr: fqm_call_establishes; leaf_alias.vpr: fqm_alias_leaf (fact (c)); leaf_tie.vpr:
  fqm_tie_member_of_element; leaf_pointer.vpr: fqm_bool_pointer_leaves (a `bool` and a pointer leaf); leaf_keep.vpr: fqm_keep_leaf (fact (d)).
  Copied again after a row's own leaf came to be printed first (leaf_alias, leaf_call, leaf_keep, leaf_pointer: the order of trigger sets alone changed).
- leaf_sites.vpr, leaf_offset.vpr: the tool's text (`--keep-vpr`) for a C file, the map's path cut to the file's name.  leaf_sites: every kind of site a framing row of a leaf can name (a guarded atom
  through a loaded pointer, a global structure's and a global array's atoms, a post-state read framed by an atom that only the `ensures` has, a row's own leaf first).
  leaf_unframed.vpr: a second leaf that no atom holds (kept out of the mutation files: its trigger set in the clause is read by nothing).
  leaf_offset: `reads_range(p + 1, n - 1)`, a range at a base offset with a compound count.
  leaf_bare.vpr: the tool's text for a C file, the map's path cut to the file's name: a quantifier that nothing before it frames (`f` owns nothing; `g`'s atom stands after it), whose framing
  row is `assert forall .. ==> false` with no prior (Audit TL2; kept out of the mutation files' list, as leaf_unframed is: its clause reads its dummy).

Viper the lowering wrote at M4.5e3 session 3 (Part F1b, the same in loop invariants and `check`s), copied from the VIR self-test's cases of the same name:

- leaf_loop_fill.vpr: fqm_loop_fill (a fill of one member over a parameter's range); leaf_loop_local.vpr: fqm_loop_local_write (a local array of structures: bound lines); leaf_loop_global.vpr:
  fqm_loop_global; leaf_loop_arrow.vpr: fqm_loop_arrow (a `p->x` that names no binder); leaf_loop_places.vpr: fqm_loop_other_place (two ranges of one type); leaf_loop_types.vpr:
  fqm_loop_other_type (two structure types of one layout); leaf_loop_pairs.vpr: fqm_loop_pairs (two classes); leaf_loop_nested.vpr: fqm_loop_nested; leaf_loop_guard.vpr: fqm_loop_two_leaves (a
  guard that reads a member: a row's own leaf first).
- leaf_check_writes.vpr: fqm_check_after_writes; leaf_check_alias.vpr, leaf_check_heap.vpr: fqm_check_alias, fqm_check_heap (a root typed by a word of the head line); leaf_check_global.vpr:
  fqm_check_global.
- leaf_loop_unheld.vpr: the tool's text (`--keep-vpr`) for a C file, the map's path cut to the file's name: a `bool` member that no place holds (a parameter the function assigns), so that the
  literal `false` of its dummy stands in the second read's rows beside the row that reports it.
- leaf_loop_cell.vpr: the tool's text for a C file, the map's path cut: a range from 1 beside a cell atom that holds element 0 (question 1981): a framing row tests a cell place under its amount.
- leaf_loop_noatom.vpr: the tool's text for a C file (the map's path cut): a named array of structures that nothing holds, so that its flag line is guarded by the framing, the literal `false`.
- leaf_loop_noatom_guard.vpr: the tool's text for tests/memory/negative/forall_struct_loop_global_unheld.c (C++20; the map's path cut): a `bool` guard that nothing holds, so that the
  literal `false` of its dummy is the condition of a `?:` in the second read's framing rows and flag line, each reported by the guard's row `==> false` earlier in the state.
- leaf_check_two_reads.vpr, leaf_loop_two_clauses.vpr, leaf_loop_two_places.vpr: the tool's text for C programs that read one member twice, the second time over a wider range (two `check`s; two
  invariant clauses; the same with no place for the second), so that the rows of the second read are its own (maps' paths cut).
- leaf_loop_held_sibling.vpr: a held member beside an unheld sibling in one clause (`x == 0 && (c == 0 || y == 0)`, `x` held through cells, `y` not): the `?:` dummy of `y` is covered by `y`'s row.
- leaf_loop_two_arrays.vpr: a member of a local array beside an owned range in one loop (two places).
- leaf_loop_one_cell.vpr: a cell under an amount as the only place of a member (the flag line's test is the cell's).
- leaf_loop_unheld_clauses.vpr: the tool's text for a C program with two clauses over a member that no place holds (a global array without `reads`; the first clause over no element, the second
  over two), so that each clause has its own rows and the second read's framing rows hold the first's dummy.
- leaf_loop_sites.vpr: the tool's text for tests/memory/forall_struct_loop_sites.c (C23): cell places of a global structure's atom and of an atom behind a loaded pointer.
- leaf_old_keep.vpr, leaf_old_bool.vpr, leaf_old_offset.vpr, leaf_old_types.vpr: the VIR self-test's `fqm_old_keep`, `_bool`, `_offset` and `_two_types` (record 0082 item 9, Part A2): `old(..)` of a member
  in a loop invariant, beside a current read of it; a `bool` leaf; a range at an offset; two ranges of two structure types.
- leaf_old_guard.vpr, leaf_old_only.vpr, leaf_old_two.vpr, leaf_old_mixed.vpr, leaf_old_clauses.vpr: the tool's text for C programs (maps' paths cut): a guarded range atom (`p == NULL ||
  owns_range(p, n)`); a clause that reads members under `old` alone; two ranges of one structure type, so that the tests under `old` are two; a scalar `old(a[k])` beside a member; two clauses
  that each read `old` of one member.

Viper the lowering wrote at abeeeb3ef8 (M4.5e3 session 4: three texts that the lint refused and the tool accepts), the tool's text (`--keep-vpr`) for C files, the map's path cut to the file's name:

- app_beside_clause.vpr: a loop's invariant that holds a user quantifier over a named array and an application of a `pure` function beside it (the obligation line's prior names both).
- callee_two_ranges.vpr: a call of a `pure` function whose `requires` holds a quantifier, at a site with two range atoms (each read of the quantifier in a guard is a chain of two membership tests).
- len_four_levels.vpr: a read of an element of a member of a member of a global structure (a `len(..) == N` whose block term has four levels of parentheses).

M4.5e3 session 4, Part F3 (a global array `g` as the pointer argument, its block `GB_g()` the root), copied from the VIR self-test's cases of the same name (`fqg_*`; the cases are hand-built VIR, the text
is the lowering's):

- block_contract.vpr: fqg_count_three; block_two.vpr: fqg_two_globals (two global blocks); block_struct.vpr: fqg_struct_unindexed (a global array of structures); block_formal.vpr: fqg_not_formal_zero
  (a formal's atom beside the global's); block_app.vpr: fqg_app_requires; block_keep.vpr: fqg_keep_reads; block_struct_two.vpr: fqg_struct_two_globals.
- block_app_quantified.vpr: the tool's text (`--keep-vpr`) for a C file, the map's path cut to the file's name: a `pure` function with a quantified `requires` applied at a global array, in a contract and
  in `f__wf` (record 0082 item 10).
- block_lemma.vpr: the tool's text for tests/memory/forall_global_contract_forms.c (C23), the map's path cut: lemmas with no parameter that quantify over a global array (the head `(amt_0: Perm)`, the body's
  `ga_g__0 := loc(GB_g__0(), 0)`), a function without a body, and a function pointer's contract.

M4.5e3 session 4, Part F2 (an array member of scalars as the pointer argument, its block `member(C, k)` the root), copied from the VIR self-test's cases of the same name (`fqa_*`; the cases are
hand-built VIR, the text is the lowering's):

- member_two.vpr: fqa_two_members (two member arrays of one structure, one of them of a member structure); member_keep.vpr: fqa_keep_reads; member_loop.vpr: fqa_loop_pointer;
  member_loop_local.vpr: fqa_loop_local; member_check.vpr: fqa_check_local; member_app_quantified.vpr: fqa_app_quantified (a `pure` function with a quantified `requires` applied at a member array);
  member_app_loop.vpr: fqa_app_loop; member_global.vpr: fqa_global_struct (`gs.a`); member_nested.vpr: fqa_member_of_member_number (`p->t.a`).
- member_pair.vpr: the tool's text of a C file (C23), the map's path cut: two member arrays in one quantifier (one structure, two structures), in contracts, a `check` and a loop, over two binders.
- loop_prior_memory.vpr: the tool's text of a C file (C23), the map's path cut: a loop's quantified invariant behind a clause that reads memory, over a range: its framing rows stand under that clause (a scalar class; refused by the lint until M4.5e3 session 4, though the tool accepts it).
- member_ground_next.vpr, member_ground_two.vpr: the tool's text of C files (C23), the map's path cut: a member array that no atom holds in the `ensures`: the ground term `assert block_of(loc(member(p, k), c)) == member(p, k)` directly before the return's row (slot 1 for `a[i + 1]`; two classes, two lines).
- block_app_fixed.vpr: fqg_app_quantified_fixed: a callee's quantified clause that reads `a[2]` (no bound variable) at a global array (record 0082 item 10, built with Commit 6).
- block_app_frame.vpr, block_mix.vpr, block_old_chain.vpr, member_audit.vpr: the tool's text of C files (C23), the map's path cut, the shapes of Audit ML: a framing row behind an application (in a global's and a member array's class), a formal's class and a block's in one quantifier in both orders, two read chains over one slot (`old(a[i]) <= a[i]`).
- member_formal_frame.vpr (C23) and member_ternary.vpr (c++20), the tool's text, the map's path cut (Audit ML, second half): a member array's site in the framing row of a formal's class (`same(q, p->a) && forall(nn, q, 5)`), and a quantifier's function that writes its range as a condition, `(0 <= i && i < n) ? a[i] >= 0 : true`, in a loop invariant over a local structure's array.

Viper the lowering wrote at M4.5e3 session 5 (Part A1, a trailing argument of a quantifier that reads memory):

- arg_check.vpr: the VIR self-test's fqc_check (a `check` whose count is a member, bound to a local before the rows); arg_check_global.vpr: fqc_check_global (the count a global array's
  element); arg_loop.vpr: fqc_loop (a member count in a loop invariant: the count's framing rows, its flag line per clause).
- arg_global.vpr: the tool's text (`--keep-vpr`) for a C file with a global structure's member array, its first element read at a fixed index, and a global scalar's cell listed in the
  member array's `f__wf` framing rows, one of them behind a guard.
- arg_guard.vpr: the tool's text for a C file: a `check`'s argument `c ? s->top : 0` and `(bool)(s != NULL && s->top > 0)`, the reads' rows under the conditions the value implies.
- arg_stale.vpr, arg_two_checks.vpr, arg_call.vpr, arg_loop_first.vpr, arg_loop_first_local.vpr, arg_loop_arm.vpr, arg_loop_global.vpr, arg_loop_own_member.vpr: the tool's text for C23 files (the map's paths cut), the programs of Audit CL's plants: two checks on one local, and a count plus a local after an assignment; two checks on two objects; a check before and after a call; a count read by a loop's first clause (a member of an uninitialized structure, an address-taken local); a loop whose count is `*n`; one whose count is a member of a global structure; one whose count is a member of a local structure.
