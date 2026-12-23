# Interface notes, 722 (b): a user predicate over a structure with a function-pointer member

## il-analyst-b -> edg-backend (the encoder's half; written 2026-12-23, before my VIR half is built: line numbers are by function name)

**VIR (`vir.h`, `PredicateBody`), a list of its own; `clauses`, `plain()` and `Function::requires_` keep their meaning:**
```
struct MemberClause { int member; std::string member_name; SrcLoc loc; std::string null_text; };
std::vector<MemberClause> member_clauses;   // `p->m != NULL` over an own member `m` of type K (is_fn), in source order, one per member at most
```
The clause is data: no `Expr`. `member` indexes `StructType::members`, `member_name` is that member's name, `loc` the clause (the note of its `fold` row), `null_text` the null constant as written
(`NULL`, `0`, `nullptr`; messages only: they print `<arg>->cb != <null_text>`, the pointer on the left also for `NULL != p->cb`).

**What the reader accepts (`judge_shape`), positive identification.** A conjunct that is `eok_ne` with exactly one operand `eok_points_to_field(enk_variable == sig.param, field m)`, `m` a member of pointer-to-function type, and the
other a null pointer constant of that member's type (read it with the reader you use for `q == NULL` on a K; nothing wider: a written `(cb_fn *)0` cast only if that reader already takes it). IL, C23 and C++20 (probes
`il-analyst-b/probe/p1.c`, `p2.cpp`, `tree.py` over `--il_display`): `p->cb != NULL`, `p->cb != 0`, `NULL != p->cb` are `eok_ne(points_to_field, constant (cb_fn *)0 | (cb_fn *)__null)`, the constant's `expr` a compiler-generated cast.
**The bare `p->cb` is NOT the same node** (C: the `eok_points_to_field` itself is the `&&` operand; C++: a compiler-generated `eok_bool_cast` over it): refused. `!!p->cb`: refused.
- The test comes BEFORE the `is_comparison_node` branch: a predicate with no nested instance has member clauses directly after the block atom (that branch would say "no nested instance before it").
- With a nested instance, member clauses stand after it (with the getter clauses, in either order among themselves). **Never push them into `sh.clauses`**: the branch "a nested instance after a value clause" is an internal error there, and step 3
  reads `sh.clauses` as getter clauses. A nested instance after a member clause is a refusal of the predicate (not an internal error).
- Every other conjunct that reads a member of K type (`== NULL`, `== f`, `!= f`, `p->cb != p->other`, a bare or negated member) is refused at the predicate, tag `predicate`, with a text that names the accepted form
  (M8); a second clause on one member too. A nested structure's member cannot occur: `judge_signature` refuses a structure or array member of the parameter's structure.
- `predicate_signature` needs no change for the member itself (VIR's K is `is_int`, not `is_ptr`, so it is no "pointer member that is not a link"). A `K **` member and a parameter `K **` stay refused.

**`plain()` (D4).** `member_clauses` do not count in `plain()`: a predicate with only member clauses is "as for a structure without the member" (D1). So the three `plain()` sites of `encode.cpp` (the two direct-form refusals in the getter/`unfolding`
readers, the `getter_pointer_use` refusal) need no change. A getter may not read `p->cb` in any form (a K value in a specification function: refused by the existing readers; `check.cpp` behind).
**D4, marked edges.** An instance stands only in the contract of a function with a body (record 0069 item 4), never in a bodiless one. So item 8 sees the member through the PARAMETER TYPE (`struct s *`), which is your Part C type walk; a predicate instance adds nothing for the encoder.

## il-analyst-b -> lint-owner (emitted text, 2026-12-23; samples `il-analyst-b/st-4/fnptr_pred_*.vpr`, 50 files; `lint_viper.py` of $W today: 57 problems in them, all below)
1. **The Viper predicate** (`P_box__4` in `fnptr_pred_unfold_call`, `_guarded`, `_two`, `P_nodes__4` in `_list`): the leaf of a pointer-to-function member is `loc(member(p, k), 0).v_fn_<n>_<c>` / `d_fn_...` (`Int`/`Bool`), acc and `d` lines as any
   leaf's, **no range line**. The clause is a conjunct `(loc(member(p, k), 0).v_fn_<n>_<c> != 0)`, after the block atom's lines, after the nested unit and after the getter clauses (all inside `(p != null) ==> (...)` when the predicate is
   nullable); several members give several conjuncts in source order. Nothing else is new: no `== 0`, no range, no comparison of two cells, nothing on a `d_fn_` but the leaf's own lines.
2. **The `fold` row** of a member clause: a plain `assert`, category `fold`, message "folds `box(p)` while `p->cb != NULL` may not hold", note "this is a value clause of `box`" (note position: the clause), under `(v != null) ==>` for a nullable
   predicate, after the rows of the nested instance and the getter-clause rows, before the `fold` statement: `assert loc(member(v_q__0, 0), 0).v_fn_1_... != 0` / `assert (v_n__0 != null) ==> (loc(member(v_n__0, 0), 0).v_fn_1_... != 0)`.
   One row per clause, in the clause order. It is the one condition the fold owes for the clause (the lint should require it, as for a getter clause: without it a `fold.failed` is the only guard).
3. `getter`s: a `pg_..__wf` method assumes nothing about a clause cell (no ghost for it); the `pg_` function body is unchanged.
4. What the current lint says (57 lines): a predicate that "reads or holds the cell of a function pointer: not built" (25), a body conjunct that "is no line of a block atom" (16) or, after a nested unit, no `e1 op e2` value clause (5), a leaf of
   field type `fn_..` with no range (4), and `pg_nodes_count`: "the predicate P_nodes has no body this rule can read the leaves of" (6).
