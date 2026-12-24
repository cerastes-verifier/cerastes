# Part V: the VIR the reader emits for record 0073 item 18 (edg-backend, for the il-analyst)

Patch (against 6d1f43fef3, applies to the branch now): `edg-backend/part-v.patch` (`src/backend/encode.cpp` only). Side tree with it built: `edg-backend/v-wt` (it also holds the scratch VIR-dump patch in its `src/vir/check.cpp`; not part of the patch).

## The shape
One `Stmt::Kind::Unfold`, `inserted`, per prefix of a chain, shortest first, each prefix once per statement, BEHIND the statement's root variables' own `unfold`s (item 6's, unchanged, same order):

- `expr` = an `Instance` of the list predicate of the node the prefix points to (`list_pred_of(list_node_of(type))`), `arg_text` = the chain's `c_text`.
- the instance's argument `a` = a FRESH expression (not the node the statement reads): `Deref(MemberAddr.m1(Local r))`, `Deref(MemberAddr.m2(Deref(MemberAddr.m1(Local r))))`, ...
  built with `b_.local`, `b_.member_addr`, `b_.deref` only. Each step: `Deref(MemberAddr(q, m))`.
- `r` is either a node variable (`list_access_var`: pointer to a node, unmarked, address not taken, no compound literal; `m1` a link by `vir::is_node_link`) or a HOLDER variable
  (`holder_access_var`; `m1` an `owning`, not `ref_to_uninit`, member whose pointee is a node: `holder_link_place`). Every later `m` is a link (`is_node_link`) of the pointee of the step before.
  Nothing else is emitted (positive identification in `link_chain`).

## What `check.cpp` and `lower.cpp` must admit
1. `check.cpp`, the inserted-`unfold` rule (about line 8344 at the base): today "an inserted `unfold` that is not of a list instance over a pointer variable". It must admit exactly the chain above (and keep refusing everything else).
2. `check.cpp`, `instance_argument` (about 4415): "the argument of a `fold` or an `unfold` is not a pointer variable": for an INSERTED one only, the chain; the unmarked-variable rule then applies to the root `r`.
3. `lower.cpp`, `inserted_unfold` (about 11509): the guard of item 18 (`r != null && perm(V1) > none && V1 != null && ... && perm(<first link cell of Vi>) == none && perm(Q(Vi)) >= write`), no row.
   A holder root has no `r`'s own `unfold` before it; `s` may be null (`perm(V1)` then is not held: check the guard's order for that case).
4. `open_nodes` (`vir.cpp`): its `Unfold` case reads `s->expr->a->kind == Local` only; item 17's "one per distinct chain prefix of item 18" counts the non-`Local` arguments, distinct over the function by (root var, member indices).
5. Nothing else in `check.cpp`/`lower.cpp`/`vir.cpp` reads an unfold's argument that I found, but `stmt_holds_fold`, `is_predicate_loop` see a chain unfold as any unfold. The reader places one in a loop only
   behind the root variable's own `unfold` (a holder chain never inside a loop, and a `switch` in a loop only over what the innermost loop holds), so no loop becomes a predicate loop by it.

## New positions of an inserted `unfold` (variables too)
Before a `Switch` statement (its controlling expression's variables and chains). Inside a loop only for a variable that the innermost loop's invariant holds (and chains rooted there).
It is pushed to the list that receives the `Switch` (so it may stand behind a `Case` label of an outer switch).

## Three examples (C23; C++20 differs only in the `int` booleans of conditions)
`if (n->next != NULL) { return n->next->value; }` (`n` a node):
```
Unfold inserted expr=Instance node(Local n)
If expr=...Deref(MemberAddr.next(Local n))...
  Unfold inserted expr=Instance node(Local n)
  Unfold inserted expr=Instance node(Deref(MemberAddr.next(Local n)))
  Return expr=Deref(MemberAddr.value(Deref(MemberAddr.next(Local n))))
```
`if (s->head->next != NULL) { return s->head->next->value; }` (`s` a holder):
```
Unfold inserted expr=Instance node(Deref(MemberAddr.head(Local s)))
If expr=Binary(Deref(MemberAddr.next(Deref(MemberAddr.head(Local s)))), Null())
  Unfold inserted expr=Instance node(Deref(MemberAddr.head(Local s)))
  Unfold inserted expr=Instance node(Deref(MemberAddr.next(Deref(MemberAddr.head(Local s)))))
  Return expr=Deref(MemberAddr.value(Deref(MemberAddr.next(Deref(MemberAddr.head(Local s))))))
```
`t->left->right->value = 7;` (`t` a tree node):
```
Unfold inserted expr=Instance tree(Local t)
Unfold inserted expr=Instance tree(Deref(MemberAddr.left(Local t)))
Unfold inserted expr=Instance tree(Deref(MemberAddr.right(Deref(MemberAddr.left(Local t)))))
Store addr=MemberAddr.value(Deref(MemberAddr.right(Deref(MemberAddr.left(Local t))))) expr=Const 7
```
`free(t->left);` gives `Unfold node(Local t)`, `Unfold node(Deref(MemberAddr.left(Local t)))`, then `ExprStmt Call free(Deref(MemberAddr.left(Local t)))`.
