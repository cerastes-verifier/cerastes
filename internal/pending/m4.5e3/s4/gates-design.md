## 6. Reading for Parts F3 and F2: the encoder edits (to be made LAST, on briefing 2)

Probes on S/frozen/base, no prover (hook silicon_timeout): S/edg-backend/probes/ (p/ 328 spelling x position, q/ computed constants and contract kinds, ty/ element types,
cxx/ C++; table.txt is the gate matrix; il_*.txt the IL dumps). "Accepted today" below means the front end and lowering take it.

### (a) What stops each spelling today, and what it shall be

Order of gates in a trailing pointer argument (forall_site_read / application): (1) front-end type test; (2) argument_form_node unfolds a folded `ck_address` constant to its
original expression unless it is a global array's own decay; (3) `&x`/`p + c` form tests; (4) reject_named_array_in_contract(use): ANY member decay (all positions, text "M4.5e1e2"),
then in a contract a global array; (5) a decayed named array outside a contract is collapsed (AddrOf / GlobalAddr, const refused); (6) else expr(use) (member_array_decay /
array_decay / row_decay refuse in a contract); (7) forall_base_ok / the application's `bare` test at the read.

| spelling (C probes) | requires, ensures today | invariant, check today | after |
|---|---|---|---|
| g, (g), &*g; gv (structures) | (4) global in a contract | accepted | contract: ACCEPTED (F3), quantifier and application |
| cg (const global), scl | (4) const text | const text | stays, same text |
| &g[0], &g[1], &gv[0] | address of `&p[e]` over a non-parameter | accepted | stays |
| g + 1, gv + 1 | pointer arithmetic over a non-parameter | accepted | stays |
| (int *)g | array_decay in a contract | accepted (forall), application refused | stays |
| 1 ? g : g, sizeof..? g : g2, _Generic, __builtin_choose_expr, (char*) casts, *&gs.a | refused (decay / kind / comma) | refused | stays |
| (0, g), (0, p->a) | comma operator | comma operator | stays |
| gm[0], *gm | row in a contract / not a named array | refused at the read | stays |
| p->a, (*p).a, p->t.a, (p->a) | (4) member | (4) member | ACCEPTED (F2) |
| gs.a, (gs).a, gs.t.a | quantifier: (4) member; application: the constant is read, member_array_decay | (4) member; application: refused at the read | ACCEPTED (F2) |
| s.a, s.t.a (local), q->a, q->t.a, rq->a | (no local in a contract) | (4) member | ACCEPTED in code (F2) |
| &p->a[0], &gs.a[0], p->a + 1, gs.a + 1 | address / arithmetic over a non-parameter | element address over a non-variable | stays |
| p[0].a, p[1].a, p->v[1].a, gs.v[1].a, p->q->a, gs.q->a, (&gs)->a | (4) member (folded application: member_array_decay) | (4) member / refused at the read | stays; new text naming M8 |
| by-value bv.a | (4) member | - | stays (contract) |
| cs.a (const structure), const local t.a | (4) member | (4) member | stays |
| p->b (pointer member) | reads memory | reads memory | stays |
| p->v, gs.v (array of structures), p->m (row array), gs.m[1] | (4) member / row / mismatch | same | stays |
| extern int h[]; | refused at the declaration (zero length) | same | stays |
| S& parameter (C++) | reference parameters are not supported at all | same | - |

IL (il_display): `cerastes_forall` is variadic, so its arguments are NEVER folded: they arrive as `array_to_pointer(var g)` / `array_to_pointer(dot_field|points_to_field)`.
A `pure` application's typed parameter folds: `g` to `ck_address` of g, offset 0, no subobject path, expr = array_to_pointer (is_array_decay_constant: collapsed as today);
`gs.a` to `ck_address` of gs, offset 0, subobject path [field a], implicit_cast, expr = cast(array_to_pointer(dot_field(gs, a))). address_as_written(c, true) holds for that
written form and not for a `?:`, `&p[e]`, `+` or `(&gs)->a` spelling (the written expression is then no decay of a member chain).

### (b) The declared count N
N is `a_type->variant.array.variant.number_of_elements` (il_def.h) of the VIR array type the argument's address points to (prog_.array_of). Each bound is checked where the
array is declared, not at the use: a global's and a static local's by check_array_type_bound (named prologue constant, or kept_constant for a literal), a member's by the same
at struct read (struct_info). So F3/F2 read no constant of their own; the one front-end constant they read is the folded ADDRESS of `gs.a`: kept_constant(c) and
address_as_written(c, true), then offset 0 and a path of field entries equal to the written chain's fields (record 0082 item 6). An unbounded `extern` is refused.

### (c) `pure` contracts and bodies
A quantifier or application in a `pure` function's `requires`/`ensures`/body runs with cx_.contract true (cx_.pure_fn / cx_.pure_body set), so (4) is the one gate
(loaded_read and value_reads_memory skip quantifiers). The lift asks one positive predicate, ordinary_contract(): contract && !annotation && annot is requires/ensures &&
routine != null && no contract type && pure_fn == null && !pure_body && !clause_mode && fn && !fn->pure && !fn->predicate (trusted functions and lemmas are ordinary, as in
Part F1a's member_reads_under_binder). Function-pointer contract types stay refused (no consumer; pin). A pure body cannot read a global at all (0041 item 12).

### The edits (all src/backend/encode.cpp)
1. new `ordinary_contract() const` (above).
2. new `member_argument_admitted(mn)` (IL, emits nothing): walk the member chain; `.m`: base a member (go on), `*ptr` (pointer root), or a structure VARIABLE: a global or
   static local that is not read-only (contract and code), or a non-const automatic local (code only); `->m`: pointer root. Pointer root: contract `enk_param_ref` of
   pointer type; code `enk_variable` of pointer type. Nothing else (no subscript, no member as a pointer operand = no load, no result, no by-value parameter, no `&gs`).
   Element of the member scalar (bool, integer, enumeration, pointer); multi-dimensional and structure member arrays not admitted.
3. new `member_array_base_ok(const Expr* a)` (VIR, second gate): MemberAddr* down to: contract: Formal of pointer type, or GlobalAddr of a non-read-only structure;
   code: Local pointer variable not address-taken, AddrOf a local structure, or GlobalAddr. Any Deref/ElemAddr on the way fails.
4. new `member_array_argument(form_node, folded_c)`: the collapsed MemberAddr. Folded: kept_constant + address_as_written(c, true) + offset 0 + path == field chain.
   Contract: contract_place_address(mn). Code: place_address(mn) with member_array_decay's tests (const_depth, in_own_initializer, ro_struct_address_ok). Then 3.
5. reject_named_array_in_contract(use, form_node, folded_c, what, read_through): member branch passes when 2 holds, the argument is read through, and the position is
   ordinary_contract() or code; else reject. New text for the not-built member forms (names record 0082 item 6 and M8; same tag, same line). A folded constant that is not
   admitted keeps today's road and text (no change of tag for a rejected program). Global branch: passes when not read_only, ordinary_contract(), read through; `const` keeps its
   text; else "in the contract of a `pure` function or predicate, a function-pointer type, or for a parameter the function does not read through (M8, record 0082 item 7)".
6. forall_site_read and application: the collapsed named-global branch also in an ordinary contract (`!cx_.contract` becomes `!cx_.contract || global`); a member branch
   before `expr(use)`; application: `is_array` for the member too, and `bare` accepts is_array in a contract. Application: lift only for a parameter named by an atom or a
   callee quantifier (`named_by_atom`).
7. forall_base_ok: an argument that is MemberAddr passes only if it IS the argument (not ElemAddr over it: `(int *)p->a` stays refused) and 3 holds; in a contract also a
   GlobalAddr to a non-read-only array that IS the argument. offset_argument_ok unchanged (element addresses over a global/member stay refused in contracts).
8. forall_deref_ok: `*a` refused for AddrOf, GlobalAddr, MemberAddr arguments in every position (drop `!cx_.contract`); contract_read's quantifier branch (`x == root &&
   forall_base_ok`) asks forall_deref_ok.
9. reject_marked_read: an argument that is a MemberAddr is marked by its chain's root (record item 4). (A marked pointer to such a structure is refused at its declaration.)
10. count_text / the application's text: the global's name or the member spelling, in a contract only (code text stays `...`: the application's text reaches messages and
    maps, V-0).
element_base/struct_range_carried (structures only), old_element_in_quantifier (check.cpp's old_in_invariant accepts a Local parameter only) and forall_body_ok need no edit.

### Questions for the orchestrator (recommendation built unless told otherwise)
- `p->a` through `const struct S *p`: the object is not declared const; scalar `const int *` parameters are accepted today and the natural consumer (`reads(*p)`) is written
  so. Recommend ACCEPT; "member array of a `const` structure" = a structure OBJECT declared const (global read-only or a const local), which stays refused.
- Function-pointer contract types: keep refused (no consumer).
