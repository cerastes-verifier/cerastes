# VIR shape of F3 and F2 arguments (il-analyst-v, M4.5e3 session 4). Basis: record 0082 items 3, 5, 6, 7, 10.

No new node kind, no new field. The pointer argument of a `Forall` (`args[k]`) or of an `Apply` (`args[k]`) is the
ADDRESS OF THE WHOLE ARRAY, type `ptr(Array(E, N))`, exactly as a named array's is today ("collapsed").  Never
`ElemAddr(<array>, 0)`.  The body of the quantifier and `ForallArg` are unchanged: `ForallArg.type` is the type of
`f`'s (the callee's) pointer parameter, `ptr(E)`; a read is `Deref(ElemAddr(ForallArg, i±c))` (+ `MemberAddr` steps
for a structure element).

## The argument node, by form
| form | where | node (outermost first) | root path |
|---|---|---|---|
| global array `g` of scalars / of structures (F3) | `requires`, `ensures` (code takes it today) | `GlobalAddr{global=g}` : `ptr(Array(E,N))` | [] |
| `p->a` | contract | `MemberAddr{a=Formal p, index=a}` : `ptr(Array(E,N))` | [a] |
| `p->t.a` | contract | `MemberAddr{a=MemberAddr{a=Formal p, index=t}, index=a}` | [t,a] |
| `gs.a` | contract, invariant, `check` | `MemberAddr{a=GlobalAddr{gs}, index=a}` | [a] |
| `s.a` (structure local; also a by-value parameter's body copy) | invariant, `check` | `MemberAddr{a=AddrOf{var=s}, index=a}` | [a] |
| `q->a` (pointer variable not address-taken; a parameter's copy is one) | invariant, `check` | `MemberAddr{a=Local{var=q}, index=a}` | [a] |

`E` is a scalar (bool, integer, enumeration, pointer) for a member array; scalar or structure for a global array.
A `static` local structure is a `Global` with an owner: taken in code as "such a global" (it is no contract name).
Rows of the root are members of `member_chain_root` (check.cpp) / `member_root` (vir.cpp); a chain that meets a load,
an `ElemAddr` or the `Result` has no admitted root (`p->q->a`, `r->a`, `v[1].a`, `p[1].a`).

## Declared count, both quantifier and application
`N = args[k]->type.pointee->count` (`Type::Array::count`), for `AddrOf`, `GlobalAddr` and `MemberAddr` alike.  For a
member it is the count of the member's declared type in the `StructType` (`members[index].type`), which the encoder
built from the declaration.  VIR cannot re-check a front-end-folded bound: the encoder's `kept_constant` rule
applies where the member type is built.

## `pure` applications
`Apply{callee, args}`; the array argument is the same node, against a parameter `ptr(E)`.  The only type mismatch
admitted is this decay, `ptr(Array(E,N))` -> `ptr(E)`, and only for a parameter the callee NAMES (atom or quantified
clause).  `gs.a` as an application argument: the front end folds it to an address constant; the encoder builds the
SAME `MemberAddr{GlobalAddr{gs}, a}` from it only where the constant's path is member steps only, offset 0, ending at
the whole array (record item 6); else refused.

## What the existing helpers read from it
| helper | reading for these arguments |
|---|---|
| `forall_arg_root` (check.cpp), `argument_root` (encode.cpp) | the node itself (no `ElemAddr`, so no offset).  An offset form (`&g[1]`, `p->a + 1`, `&p->a[0]`) is an `ElemAddr` over the array: root != argument, refused (the new roots require root == argument) |
| `member_root` / `member_chain_root` of the argument | the object root (`Formal`, `GlobalAddr`, `AddrOf`, `Local`) and the root path |
| `bound_read` | reads the BODY only: unchanged.  F2: `Class`, empty leaf path.  F3 structures: leaf path = member steps after the index |
| `HvqKey` (lower.cpp; only f__wf, so contract roots only) | root = the argument's root NODE: a `Formal` (its number) or a `Global` (its id, numbered apart from formals); root_path = the member steps of the argument; leaf_path = the read's.  Name `hvq_<m>__<root>{_r<k>}{_m<k>}_<pre|post>` |
| `quantified_callee_offset`, `collect_quantified_formals` (vir.cpp) | looks at `ElemAddr` args only / at the CALLEE's formals: neither sees these arguments (see arg-table.md, item 10) |

## Where `index` would mislead (each must read the node, never `->index` of the argument)
- `MemberAddr::index` is a MEMBER number; `GlobalAddr::index` is 0; only `Formal::index` is a parameter number.
  `p->a` read by `index` would take the ghost, tie or keep fact of the formal numbered like the member; `g`, formal 0's.
- `marked_reads` (check.cpp): tests `arg->kind == Formal` on the whole argument; F2 needs `member_chain_root(arg)`.
- Any `root->kind != Formal` test (`forall_shape` contract bases, `apply`'s `in_pure` roots, `forall_base_ok`):
  refuses them until widened by name (fail closed).
- A `MemberAddr`/`GlobalAddr` of an array type is a pointer-to-array VALUE: check.cpp admits it only through
  `array_addr_ok_`; a member also needs `ok_members_` in a contract (`mark_contract_place`).

## `const`
VIR types carry no `const`.  Only `Global::read_only` (const objects with known values) and `Var::frozen` (a `const` local
or by-value parameter structure, record 0078 item 2) are visible to check.cpp: the encoder refuses a `const` array and a
member of a `const` structure by the C type; the checker refuses those two flags as a backstop.
