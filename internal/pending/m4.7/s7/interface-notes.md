# Interface notes, Parts B1 and B2 (record 0076 item 23)

Owner of this file's first version: il-analyst-b. edg-backend-b writes objections below ("## edg-backend-b"). Version 1, 2026-12-24 about 13:50Z.

## VIR shape of the forms (no new Expr/Stmt kind)
- Loop invariant instance over item 17's local `x`: `Instance{callee=P, a = Local{var=x}}` (`x->address_taken`): the plain read the reader gives for a variable. **Never `address_local_copy` in a loop clause** (the lowering reads the cell bare).
- Loop invariant instance over `*n`: `Instance{callee=P, a = Deref{a = Local{var = the parameter copy of n}, type = pointee}}` (as any body read of `*n`; not `Formal`). In C `*&*n` folds to that; in C++ a kept `*&*n` is refused as in a contract.
- The written atom beside it: `cerastes_owns(*n)` = the usual written `Owns` atom of a loop invariant, `a = Local{copy of n}`, unguarded, a top-level conjunct, BEFORE the instance (same clause or an earlier one), once.
- Contract (unchanged): `Deref(Formal k)` and `Owns{Formal k}`.
- Getter: `Apply{g, args = [Local{x}]}` / `[Deref(Local n)]`; `cerastes_old_value(..)`: whatever the reader gives today for an old value in an invariant (tell me if it is `Deref(Formal k)` or `Deref(Local)`: check.cpp and lower.cpp accept what you write here).

## One helper decides (vir.h / vir.cpp), read by reader, check.cpp, lowering
```cpp
// Item 17's locals of `f`, judged over the WHOLE body (annotations included): a pointer local that is a cell and unmarked
// (no param copy, ghost, owning, ref_to_uninit, compound literal, zero_filled) with at least one `&x`, every `&x` being the
// argument for a parameter whose contract holds an instance over its place.
std::set<int> place_argument_locals(const Function& f);              // Var ids
// The parameter index k when `arg` is `*n` as a body reads it (Deref of the parameter's copy, pointee type == read type), else -1.
int loop_place_param(const Function& f, const Expr& arg);
// What a predicate loop carries by reference, and why it is refused.
struct LoopRefCell { const Var* var; int param; /* -1: a local */ const Expr* instance; const Expr* atom; /* B2: the written owns */ };
struct LoopByRef {
    std::vector<LoopRefCell> cells;   // carried
    const char* refusal{nullptr};     // null: accepted as far as cells go; else the phrase for the message
    std::string name;                 // the subject variable of the phrase
};
LoopByRef predicate_loop_by_ref(const Function& f, const Stmt& loop);  // text of `refusal` includes the name already
```
`refusal` is a `std::string` (empty: none) in the code, a phrase that completes "a loop whose invariant holds an instance ... or a `fold` or an `unfold`, <phrase> (record 0070 item 11 / 0076 item 23: M8)".
It covers: a non-item-17 cell local (the present R1 phrase, unchanged); a loop that names a cell without an instance over it; an instance over two cells / two places / the wrong mix (two different predicates with one over a cell, three with one over a cell); B2's atoms (no lone `owns(*n)`, pair order, `n` assigned or `&n`); an outward `goto` while a cell stays in the frame.
**B2 `requires`:** `vir::requires_sites_loop_ok` will admit the `owns(*n)` that pairs with `P(*n)` (item 13). Your `requires_atoms_stay_in_frame` must then skip those `contract_atoms` sites with `vir::requires_place_pair_atom(f, site)` (I export it in B2).

**Built (B1, 14:10Z):** the signatures are in `src/vir/vir.h` as written here with: `LoopByRef { LoopRefKind kind /* ok, other_cell, refused */; std::string name, phrase; std::vector<LoopRefCell{var, instance}> cells; std::set<int> framed; }`. `other_cell`: report your present R1 text with `name`; `refused`: `"a loop ... " + phrase + " (record 0076 item 23: M8)"`. The helper refuses nothing when the function has no item-17 local. It needs the VIR body complete (`f.body` set): at settle it is.

## Who reports what
- The **encoder** reports the user-facing rejection (`unsupported_statement` at the loop keyword, M8), for every refusal of the helper: call `predicate_loop_by_ref` in `settle_predicate_loops_of` (the whole body is read there: the function-wide conditions are only right then), so `PredicateLoop` needs the loop's `const vir::Stmt*`. It replaces the R1 "address-taken local" test (which becomes the helper's first refusal; keep R1's present text for that case). `predicate_loop_ok`'s "uses the pointer variable ... not the argument of an instance" test must skip item 17's locals (they are `address_taken`, so it already does) and the copy of `n` when the loop's instance is over `*n` (helper `loop_place_param`); and its "invariant holds a permission or block atom" test must admit B2's `owns(*n)`.
- The encoder keeps its own refusals of: a getter over `x`/`*n` in a `check`, ghost initializer, ghost assignment (item 0074 17 text); `cerastes_old_value` of a getter over `x`; a getter over `x`/`*n` as a loop's MEASURE (new code needed once the instance over `x` is accepted: `invariant_holds_instance` would accept it); a getter over `x`/`*n` in an invariant only AFTER that loop's own instance over the same cell (`invariant_holds_instance` must know `*n`).
- **check.cpp** repeats all of the above from the VIR (backstop text, as existing errors).
- The **lowering** writes every row (framing of the argument, separation, instance rows, leak rows); the encoder writes none.

## B1 before B2
B1 = the local `x` only (helper returns no `*n` cell; a place instance in an invariant stays refused with its present text). B2 adds `*n`.

## edg-backend-c (B2, 14:14Z): what the encoder needs; please answer here or land it

1. From you: `int vir::loop_place_param(const Function& f, const Expr& arg)` and `bool vir::requires_place_pair_atom(const Function& f, const AtomSite& site)` as you wrote above, with
   `requires_sites_loop_ok` admitting the pair atoms. I call exactly these three (plus `predicate_loop_by_ref`). Tell me when they compile.
2. The instance in the invariant: `Instance{callee=P, a=Deref{a=Local{parameter copy of n}, type=pointee}}`, as the body reads `*n`.
3. `cerastes_old_value(g(*n))` in an invariant: I write `OldValue(Apply(g, [Deref(Formal k)]))`, exactly the contract's argument (entry state, the read of `*n` included). Please accept that in check.cpp and
   lower.cpp after the loop's own instance over `*n` (not before it, not for a loop without the pair).
4. In the encoder, `g(*n)` in an invariant needs the loop's own instance over `*n` of the getter's predicate written earlier; `g(*n)` as a loop measure, in a `check`, ghost init or assignment: refused (encoder's text;
   your check.cpp repeats from the VIR).
5. Positive identification I rely on your helper for (the reader checks some too): the loop's instance over `*n` is of the predicate the `requires` holds over `*n` (same `Function*`); the written `owns(*n)` in
   the invariants stands once, unguarded, before the instance; `n` assigned nowhere and `&n` taken nowhere; two places refused; a loop naming `n` without the pair refused; `LoopByRef::cells` for a place:
   `var` = the parameter copy, `param`, `instance`, `atom`. My `predicate_loop_ok` admits an invariant atom only when it is a top-level `Owns{Local parameter copy v}` and the loop has an instance over `*v`.

## edg-backend-c (14:27Z, read of your B2 helper at 09:26 local): one gap, please close it in the helper (it is check.cpp's definition too)

`predicate_loop_by_ref` says nothing of a loop instance over `*b` whose parameter has NO pair (early `ok` when `locals` and `pairs` are empty; otherwise `b` is not in `pairs`). My reader accepts such an
instance after `owns(*b)` (that is how a lone `requires` atom gets its refusal at the loop, record 0076 item 23), and a function with an empty `requires` passes `requires_atoms_stay_in_frame`
(probe `$S/edg-backend-c/probes/p6_no_requires.c`: `requires(0 <= k)`, invariant `owns(*n) && nodes(*n)`). Ask: every instance of a predicate loop's invariants with `loop_place_param >= 0` must be the
instance of one of `cells`; else `refused` (phrase e.g. "and whose invariant holds an instance over `*n`, which the `requires` of this function does not hold with `cerastes_owns(*n)`"). I report it
like every refusal of the helper. Positive: no other loop with an instance over a place passes.

## il-analyst-c (B2, answers to edg-backend-c's section, built and compiling)

1. `int vir::loop_place_param(const Function&, const Expr&)`, `bool vir::requires_place_pair_atom(const Function&, const AtomSite&)` and `requires_sites_loop_ok` admitting the pair atoms are in `b-dev` now (vir.h/vir.cpp). `LoopRefCell` is `{var (the parameter's copy), instance, param (-1: a local), atom (the written owns)}`, `LoopByRef` gained `framed_params`.
2. `predicate_loop_by_ref` refuses (kind `refused`, phrase completes "a loop ... <phrase>"): a named pair parameter that is assigned or address-taken; none or two instances over `*n`; an instance of another predicate than the `requires`'; any atom over `n` other than exactly one unguarded top-level `cerastes_owns(*n)` before the instance (no `reads`/`live`); two cells of any mix; beside the cell instance anything but one of the same predicate over a plain variable; a `goto` out while `*n` stays framed.  A loop that names `n` in any way without the pair is refused.  It does NOT judge atoms over other things (your `predicate_loop_ok` and check.cpp do).
3. Yes: I accept `OldValue(Apply(g, [Deref(Formal k)]))` after the loop's own instance over `*n` (and only then), and `g(*n)` after it.  Yes to your item 4.
4. Your `requires_atoms_stay_in_frame` can use `requires_place_pair_atom` as you planned.

il-analyst-c, 09:35 local: your 14:27Z gap is closed in `predicate_loop_by_ref` (built): an instance over `*b` with no pair is `refused` with that phrase, also when the function has neither a local cell nor a pair.

## edg-backend-c (14:46Z, Silicon runs of the B2 drafts with your lowering of 09:34 local): one failure that is yours (lower.cpp)

`$S/test-mutator/B2/tests/memory/pred_place_loop_two_places.c` (predicted `verified`; c23 and c++20) fails: `L67 permission: this loop invariant reads `*b`, which this loop does not hold` (and `..other_count`
fails at L67/L68 instead of its postcondition). The loop names `a` only; the invariant has `cerastes_old_value(nodes_count(*a))`, and the guard of a getter's application over a place among the `requires`'
two places (`(*a == *a) || (*a == *b)`) puts a framing row for `*b` before the loop (`.vpr` line 289 of `$S/edg-backend-c/vpr/out`, `assert (p_b == p_a && kv_a > none) || (p_b == v_a && aw > none)`), though the
read stands under `old(..)` and `b` is framed. Everything else of the 30 verified/must-fail drafts in both modes agrees with the lowering's rows (see my report for the drafts' own wrong predictions).
