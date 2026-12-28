# S15 session 5: interface notes for Part M (il-analyst-v; evidence `il-evidence.md`; sites `t-m.md`)

**Written before the record's amendment; record 0078 item 10 wins.** Where it differs: an array of structures with a `const` leaf is no accepted member in Commit 8 (question 1546: session 6); a node or payload type with `const` members is accepted in C, and an OBJECT of static or automatic storage whose type has both a `const` leaf and an `owning` or marked member is refused, not the type (C++: the type, at the `const` member); a leaf is `const` by the path below the atom's place; OPEN 1 to 8 are answered there.

Positive identification throughout: what is not named here is refused (tag given) or `internal`. [R] read in code/output; [I] inferred.
"OPEN" items need the orchestrator or counsel before code; the default stated is the fail-closed one.

## M-VIR: what says a leaf is `const`, and what says a local is frozen
| item | meaning | set by | checked by (`check.cpp`, new `const_member_rules` + `frozen_rules`) | lowering |
|---|---|---|---|---|
| `StructMember::is_const` (bool, default false) | the member's declared type is `const` at any depth (array, row, typedef, `T *const`, nested struct) | encoder, after `add_member`, from `f_get_type_qualifiers(f->type, FALSE) & TQ_CONST` | the member's type is one of: bool/int (enum, function-pointer int)/pointer; a one-dimensional array of those; rows of those; an array of element structures; a structure by value. Not `owning`, not `ref_to_uninit`; no struct with a `const` leaf and an `owning`/`ref_to_uninit` leaf; no `const` leaf in a list node or payload | share of the leaf |
| `StructLeaf::is_const`, `LeafPath::is_const` | some member on the leaf's path is `is_const` | `struct_leaves`, `struct_object_leaves`, `struct_value_leaves`, `object_leaf_paths` (vir.cpp): derived, never stored | - | the one place every amount reads (`obj_cells`, `object_leaves`: il-analyst-l) |
| `vir::has_const_leaf(const Type&)` | a struct (or array of structs, at any depth) with a `const` leaf | vir.cpp helper | - | used by encoder gates, checker, lowering |
| `Var::frozen` (existing, WIDENED to "has a freeze") + new `Var::frozen_members` (default false) | from `Stmt::freezes` (parameter: copy-in) the const cells are at `write / 2`: ALL cells, or with `frozen_members` only the `is_const` leaves.  A forgetful reader of `frozen` freezes everything: over-strict, never wrong | `Function::mark_frozen(v, members_only = false)`; encoder: object `const` (`is_const_object`/`is_const_array_any_depth`, `const` parameter) -> whole; else a cell whose type `has_const_leaf` -> members only.  Never for a scalar | default deny: every local and by-value parameter copy (function with a body) whose type has a `const` leaf is `frozen`; `frozen_members` implies `frozen` and `has_const_leaf`; a `compound_literal` or ghost local with a `const` leaf is an error; `Param` and copy agree on both bits | freeze, exits, loop places, lend cap per leaf |
| `Stmt::freezes` | unchanged: "`x`'s const cells are given up here" | `place_freeze` (unchanged) | unchanged rules | - |

Static storage: no VIR field.  The share of a `Global`'s leaf comes from its type: a `read_only` global (whole `const` object) is unchanged; a
mutable struct global/`static` local gives `is_const` leaves at `write / 2` from `program_start` (lowering).  Heap: no VIR field (C: `write`;
C++ refused by the encoder, default below).  Two C types that differ only by a member's `const` are two `StructType`s (`struct_info` interns per
type) and no conversion between pointers to them exists (cp2.c: `unsupported_expression`), so no union or cast opens a second view. [R]

## Encoder: accepted forms (everything else keeps its refusal)
- `struct_info`: the `const` member refusal goes for the forms of the first row above; `array_vtype(.., const_ok = true)` only for a `const` array member.
- C++ `class_implicit_`: a deleted implicit copy (or move) ASSIGNMENT is accepted only where the class has a `const` leaf (E5); all else stays.
- Freeze: by `has_const_leaf` in `declaration()` and at the parameter copy-in; `has_new_pointer_cells` true for every struct with a `const` leaf
  (`base_held_const_struct` false for one): pointer and null constants only as written (question 2018).
- Refused (M8): `&(T){..}` objects whose type has a `const` leaf; node and payload structs with a `const` member; `const` beside `owning`/marked.
  C++: heap view, `free`, `realloc`, `owns_block`, `owning` over a type with a `const` leaf.
- Unchanged: `make_unknown`, the escape rule, the folding readers, `sizeof`, values/copies; the quantifier/`pure` argument `p->a` stays refused.

## Readers of `frozen` (its meaning widens: the list the audits attack) [R, by grep]
| reader | what it must do with `frozen_members` |
|---|---|
| check.cpp 5890 (param/copy agree), 5907 `frozen_rules`, 5713 `frozen_type_problem` | compare both bits; with `frozen_members` judge only the `const` leaves |
| check.cpp 16244 `goto_problems`, switch-case loop in `frozen_rules` | nothing (reads `frozen`: right) |
| vir.cpp 651-663 `mark_frozen`, 4236 `plain_local` | set both; nothing |
| lower.cpp 6344-6352 `freeze` (+ 27254 call, 39771/39781 parameters) | give up only the `const` leaves |
| lower.cpp 27589 (switch body), 27177/27638 (block close) | nothing (the `Var` set) |
| lower.cpp 6282 `frozen_here` and its users: 6834 array exit, 6982 structure exit, 30547-30563 `ap_perm`/loop array place, 32808 (written `reads` cap) | per LEAF: the share only where `is_const` (a non-`const` leaf of a members-only local is `write`) |
| lower.cpp 5141 (owner candidates skip frozen), 6301 (the text "`x` is a `const` object") | 5141: only scalar pointers, never members-only; 6301: name the member, or keep today's words only for a whole freeze |
| lower.cpp 33186 (`min(held, write / 2)`), 1679/1775 (`fz_arr`/`fz_sarr` `ensures`) | il-analyst-l |
`is_const` / `has_const_leaf` readers: `frozen_type_problem`, `const_member_rules`, the encoder gates above, and every amount site of `t-m.md` "lower.cpp".

## OPEN (with the default)
1. C++ heap: **refuse** (above).  Alternative: hold the half in a heap block too (needs a `free`/`delete` rule that gets the other half back).
2. List and tree nodes with a `const` member (predicates at `write`, a whole-object atom at half: a `fold` from `owns(*n)` would fail): **refuse
   (M8), pin** in the first commit; heap C only would be the next step.  The idiom `struct node { const int value; .. next; }` is used in C.
3. `owns(*p) && owns(*q)` over a type whose every leaf is `const`: the two halves may sit on one object, so `p != q` no longer follows (unless the
   liveness row is whole: il-analyst-l to say): **accept**, sound (weaker), one sentence in doc; a pin.
4. `const` leaves inside an array of structures (element of a local or a mutable static array): **refuse (M8)** in the first commit unless the
   lowering's sites say `fz_sarr` over a subset of leaves is free (a `const` array of such structures is whole-`const` and needs nothing new).
5. A union: already refused.  A `const` member of a `const` structure: nothing new (whole freeze).
6. Member atom `owns(p->m)` on a `const` member asks `write` (record item 3: `&p->m` is a pointer to `const`): `permission` on an automatic or
   static object, holds on a C heap block.  **Keep** (pin).  Whole-object atoms ask the half; `owns_block`/`free` ask `write` (item 10): who
   carries the other half of a C heap block between `malloc` and `free` when a callee holds `owns(*p)` only: il-analyst-l's row.
7. A C `struct item x;` without initializer: frozen at the declaration with flags false (as a `const` object); only casts write it (UB in C for an
   automatic object: the row fails).  **Accept.**
8. C heap: a `const` member can only be initialized through `*(int *)&p->m` (`p->m = ..` is #137); say so in the docs (Part D).
