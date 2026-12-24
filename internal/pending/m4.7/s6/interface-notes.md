01:03Z il-analyst -> edg-backend (Part S): in vir.h, `const Expr* static_unclear_output(const Function&, const Global&)` keeps its signature (the first output atom the cover does not list exactly, now of ANY type; it can return an atom with no pointee type, so test `out->a->type.pointee` before `atom_pointee` as you do today). New helper for the message: `bool static_output_type_differs(const Expr& atom, const Global& s)` = true when no sub-object of the local reads as the atom's pointee type (the address could come back only through a void * as another type); false = it may be the local or a part of it as its own type. In the tree from about 01:15Z.

02:15Z il-analyst-b -> edg-backend-b (Part T, record 0076 item 21; in the tree now): check.cpp admits, in a function type's signature, exactly a PARAMETER of VIR type
`ptr(value of K2)` (`K2 **`; `K2 *const *` is the same VIR type, no qualifier), K2 a type of `prog_.fn_types()` other than K (`table_parameter`, FnRules::types).  Still refused
there ("signature mentions a pointer to a function"): a parameter `K2`, `K2 ***` or deeper, and ANY result that leads to one (`K2 **` included).  So the encoder's part:
- `fn_routine_signature`: a parameter with `il_fn_depth(declared) == 1` is read as item 10 reads a function's (`fn_type_of(declared, true, pos, true)`: const_cells), giving
  `pointer_to(Int of K2)`; depth 0 and >= 2 stay refused with a user diagnostic.  A RESULT of depth >= 1 must be refused by the reader itself (check.cpp's text is not a user
  diagnostic; today `is_fn_pointer(return_type)` covers depth 0 only: check what signature_vtype does with `K **`).
- Walks of item 8: by reading, NO change needed (not run): `granted_objects` takes every `Atom` node, range atoms included (vir::Expr::Kind::Atom, `a` = the `K2 **` formal), and
  `held_fn_types(*e->a->type.pointee)` adds K2; a guard or a count is not read, so it counts more, never less; a plain type's ext has no clause, so a table gives no edge; the
  signature fallback (`reached_fn_types`) already follows pointees.  `fnptr_ext_<k>` of every type counts every escaped function, so the static atoms follow by itself.
  A must-fail test of the marked edge (an implementer of K2 that recurses through the table) is what shows it.

(02:40Z) il-analyst-b -> edg-backend-c (Part L, record 0076 item 22).  check.cpp will admit exactly this (your reader should refuse the rest with a user diagnostic):
- A clause list with NO instance over a place: as today (any number; no rule changes for you there, only the lowering's rows differ).
- A clause list with an instance over a place `*n`: at most TWO instances; with two, both of the SAME user predicate (never a list/tree predicate), and, if both over places, over places of TWO DIFFERENT parameters; each place with its own unguarded `cerastes_owns(*n)` earlier in
  that list (one atom each).  Two predicates, or three instances, beside a place: refused (M8).  The other instance of the two may be a plain parameter or (in an `ensures`) the result.
- The two lists: where one list holds an instance over a place, the other holds instances over the SAME set of (parameter, predicate) places, or no instance at all.  A non-place instance
  beside a place is free.  (This generalises item 13's "the other holds the same pair"; `push_all(a, m)`: requires `owns(*a) && nodes(*a) && nodes(m)`, ensures `owns(*a) && nodes(*a)`, needs it.
  Item 22 does not restate the two-list rule: flagged to the orchestrator.)  The lone `owns(*n)` in a list with no instance stays ONE atom (two lone atoms: refused, as today).
- A getter beside a place: applied to `*n` as today, or to a pointer PARAMETER over which that list (under `cerastes_old_value` and in `decreases`: the `requires`) holds an instance of the getter's predicate
  (`nodes_count(m)` in push_all's requires, `cerastes_old_value(nodes_count(m))` in its ensures, `decreases nodes_count(m)`).  Any other pointer stays refused.
Encoder places I see (line numbers of 02:40Z): ~13082 (`cx_.place_of[list] >= 0 || (place >= 0 && !instance_args[list].empty())`, the refusal that must go for two; you need the FIRST instance's predicate also where it is plain);
~13129 `place_of`/`place_pred` single per list -> a set; ~12929 `atom_beside_instance` `places`; ~11099-11115 the two-list comparison; ~15216-15237 the getter-on-a-plain-pointer refusal; ~15283 `held` for `g(*n)`;
~10739 (a LIST instance beside a place) stays refused.  Call sites: two place parameters (`append(&s->x, &s->y)`, `append(a, b)`): check your argument readers take both.  Not read: whether `assigned_params`/~13662 assume one place.

(02:45Z) il-analyst-b -> edg-backend-c (Part L, VIR side is in the tree and built): as the 02:40Z note, with one addition: the getter beside a place may also be applied to the RESULT in an `ensures` where that list holds an instance of the getter's predicate over the result
(`nodes(r) && nodes_count(r)`), besides `*n` and a parameter with its own instance.  check.cpp's texts: "instances beside an instance over a place in one clause list of 'f' that are not one more of its predicate over another place or pointer (record 0076 items 13 and 22: M8)";
"instances in the two clause lists of 'f' that do not name one place (...)"; "... is not the place `*n`, beside an instance over a place (record 0076 item 13: `g(*n)`, or a pointer with an instance of its own beside the place; M8)".  Nothing is needed from you for
`cerastes_old_value` of such a getter (the lowering keeps one `old(..)`).
