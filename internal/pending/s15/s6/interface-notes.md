# S15 session 6: interface notes for Part E (il-analyst-V; lines of `647a0f9f3f`; [R] read in code, [P] probed, [I] inferred)

## 1. Representation: no new VIR field or statement
- Local array: `Var` of array type, `address_taken`; `frozen` + `frozen_members` when not `const` as a whole and `has_const_leaf(type)`. The encoder already computes this (`declaration()`,
  `encode.cpp` 54709 `members = !whole && has_const_leaf(vt.t)` -> `mark_frozen(var, true)`), so only `array_vtype` 1405 keeps arrays out [R]. `Stmt::freezes` as item 2; C's array without
  an initializer is frozen at its declaration. `mark_frozen` (`vir.cpp` 689-705) needs NO change.
- Member array of a structure local or parameter copy: the STRUCTURE's `frozen_members` covers it (`has_const_leaf(struct)` recurses through arrays; copy-in at 12239 too). No second flag.
- **TRAP (silent if missed):** `struct_object_leaves` gives a member array of structures ONE leaf (`aggregate_element`), whose `is_const` names only the members down to the array, not the
  element's. A test `!x.frozen_members || leaf.is_const` / `al.is_const` SKIPS `struct item it[2]`: `lower.cpp` 6653 (freeze), 6635, and the checker's `frozen_type_problem` (6215, mine).
  The condition must be `al.is_const || has_const_leaf(al.element)`, and then only the element's `const` leaves are given up (`fz_carr_<E>`, not `fz_sarr_<E>`).
- `fz_carr_<E>(r, n)`: chosen by the lowering from the array's own freeze: whole (`frozen && !frozen_members`, or under a `const` member) -> `fz_sarr_<E>`; else `fz_carr_<E>`.

## 2. How a leaf's flag travels
- One decider for "does this type need care": `vir::has_const_leaf(const Type&)` (`vir.cpp` 476; any `const` member at any depth, through arrays and by-value members). Do not rewrite it.
  It does NOT see a `const` above the type (a `const` member holding the array): callers pass that separately.
- Flags that are FULL PATH (OR of every member from the root): `LeafPath::is_const`, `ValueCell::is_const`, `Cell::is_const`, scalar `StructLeaf::is_const` [R `vir.cpp` 67-105, 288-389].
- Flags that are PARTIAL: `ArrLeaf::is_const` (outer, down to the array); `ElemLeaf`/`ElemEntry`/`RLeaf::is_const` (ELEMENT-RELATIVE: `elem_leaves_ext` 3454 walks the element type alone).
  **An element leaf's amount is `outer.is_const || el.is_const`** (as `lower.cpp` 13985 does). For a local, global or range array the outer is false; for a member array it is
  `al.is_const` (false in every Part E form, see 3); whole freeze -> every leaf at the half. An encoder/lowering never derives a flag from `StructMember::is_const` again.
- `ap.is_const` in `loop()` (34814, 34919, 34961, 35010): per element leaf, the same OR.
- `has_const_element_array(t, under_const)` is private to `check.cpp` (12599). Encoder and lowering need no copy: they use `has_const_leaf(element)`.

## 3. Checker rules in Part E (il-analyst-V). One shared positive helper, `const_elements_supported(t, under_const)`
Walks `t`; every array of structures it finds with a `const` leaf (or under a `const` member) must be: not under a `const` member, one dimension (element is a structure), count != 0,
element passing `frozen_element_problem` (every leaf a cell, a row or an array of cells; no `owning`/marked leaf; no nested array of structures or matrix). Anything else: error.
| rule | today | Part E |
|---|---|---|
| `const_atom_rule` 6092, range branch | any range over `has_const_leaf(pointee)` | pointee a structure passing the element test, or an array of such (a global's whole-array atom: pointee is the ARRAY type); else error |
| `const_atom_rule`, `OwnsBlock` with count | refused | accepted for a pointee passing the element test. The VIR has no C/C++ flag: the C++ refusal is the ENCODER's alone (as for one object today) |
| `const_atom_rule`, `has_const_element_array` branch | any non-`Live` atom | error only where the helper refuses |
| `global_rule` 3491 | mutable global with such an array | error only where the helper refuses (a `static` local is a `Global` with `owner`) |
| `frozen_rules` 6419 | `frozen_members` needs a structure | also an array whose element is a structure with a `const` leaf |
| `frozen_rules` 6425 | struct holding such an array refused | error only where the helper refuses |
| `frozen_type_problem` 6193 | `members_only && !is_struct` = "other"; skips `!leaf.is_const` | arrays of structures allowed under `members_only` (rows/scalars not); aggregate leaf judged when `has_const_leaf(element)` |
| default deny 6401-6413 | object with `const` leaf not frozen = internal | unchanged (already covers the arrays) |
| `through_const_member` 8715 / `array_argument` 8734 | member chain only; global array of structures accepted | open point O2 |
An array of structures under a `const` member stays refused (encoder `const_member_form` 26661 -> 65479 [P: `const struct pt q[2];` member refused]); the checker's `const_member_rules`
accepts that member kind, so the helper's `under_const` refusal must stay in all the rows above.

## 4. Rule 1552 (a contract that nothing checks: the gate is as in `const_contract_rule`: `body == nullptr`, trusted, not pure/predicate/lemma)
Refuse, at the atom, every atom of the `requires` (guarded or not) for which `under_index(atom)` holds, P = `atom->a->type.pointee`:
- `OwnsRange` (range atom, element atom, global whole-array atom, counted `owning` parameter 11077): `has_const_leaf(*P)` (P a structure or, for a global, the array).
- `Owns`, P an array (a member-array atom `owns(p->it)`): `has_const_leaf(*P)`.
- `Owns`, P a structure: some leaf of `object_leaf_paths(*P)` has `is_const && indexes() != 0` AND the leaf lies inside an array of structures. (A `const` array member of SCALARS
  keeps its existing refusal and message in `reject_unrestated_const_leaves`; existing `expect:` lines must not move. New test first, old path after.)
- `OwnsBlock`, `Reads`, `ReadsRange`, `Live`, and every `ensures` atom: not refused.
Encoder: a test of its own BEFORE `if (atoms.held.empty()) return;` (16824), over `vir::contract_atoms(f)`; do not put these atoms into `ConstAtoms::safe` (today `const_atoms_of`
files a range atom as licensing the read). Since the atom itself is refused, no read of the leaf can be licensed by it. Diag `unsupported_annotation`. Checker: the same predicate
(mine) in `const_contract_rule`, ahead of `const_restated_rule`/`held`, message "internal: ...". Encoder and checker must agree exactly.

## 5. What the VIR or the Viper head lines must gain (il-analyst-L and lint-owner; not mine)
- VIR: nothing.
- `cerastes:const-leaves`: `const_leaf_words` (`lower.cpp` 1045-1099) writes a type's word only on `alloc_<struct>` and on heads with a witness `=<struct>`. `alloc_arr_<E>`, `fz_sarr_<E>`
  have none [P: `const struct item a[2]` gives no word on `alloc_arr_struct_0_item`, `fz_sarr_struct_0_item`, nor on the function; `g(const struct item *)` has it]. A program whose only
  `item`s are a local or global array would state `write / 2` with no word. The lint (`lint_viper.py` `const_word_table`, 12471+) also forbids a word on a head that neither is
  `alloc_<type>` nor witnesses the type, so `required` must learn `fz_carr_<E>` (and where a global array's `program_start` needs it).
- Member arrays: a head naming only `shelf` needs the word of its element type `item` too (the lint resolves a leaf by the element type); today that is a violation.
- `fz_carr_<E>`: name `"fz_carr_" + struct_suffix(E)`, registered beside `agg_freeze_method` (1232-1270, 4208), body empty, clauses for `E`'s `const` leaves only.
- Element allocation (`alloc_arr_<E>`): unchanged (full permission).

## Open (orchestrator / counsel)
- O1. A `const` member that is an array of structures: stays refused (not in §3's "not const as a whole"). Default: keep; the helper refuses it.
- O2. A quantifier / `pure` argument over such an array (member array `p->it`, named global or local array): `array_argument` does not look at the element. Under 1558 the checker should refuse
  (`has_const_leaf(element)`, unless the whole array is `const`) until T-F shows the rows. Default: refuse in the checker too; same test in the encoder.
- O3. The words of section 5 (lowering and lint must agree before Commit 10).
