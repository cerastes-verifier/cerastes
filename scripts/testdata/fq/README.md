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
