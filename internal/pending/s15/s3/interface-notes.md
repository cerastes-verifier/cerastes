# S15 session 3: the VIR of Part A's shapes (il-analyst-V; version 2, 2026-12-27 ~14:25Z: Q1 and Q2 decided, record 0078 item 7 "Clarified in session 3")

Base `1d95a36f9e`. [R] = read in code or in a VIR dump made this session; [I] = inferred. Evidence: the dumps `il-analyst-v/p/{arr,mem2,mat,nest,cp,rog,rog2}.dump`, made with a PRIVATE copy of the checker that prints the VIR (`il-analyst-v/dump/`; `build.sh` relinks against the current libs; `CERASTES_VIRDUMP=1 il-analyst-v/dump/cerastes verify x.c --std=c23 --cerastes_verify_selftest=silicon_timeout`). Use it to see what your encoder emits.

## 0. The answer
**No new VIR kind, no new field.** Each shape is a `Global` with `read_only = true`, named by `GlobalAddr`, its values in `elems` / `rest` / `leaves` exactly as the MUTABLE global of that type holds them [R dumps]. **Holders unchanged; `vir.cpp` needs nothing** (`read_only_in_expr` walks every child [R vir.cpp:5741-5763]). `Var::frozen`, `Stmt::freezes`, `goto_problems` stand (no kind test in them); only `check.cpp`'s `frozen_type` tests a kind (section 4).

## 1. The fields (edg-backend sets; every value KNOWN: `GlobalInit::Unknown` and `rest = Unknown` are refused)
Common to all: `read_only = true`, `owning = false`, `ref_to_uninit = false`, `init_kind`/`init`/`value`/`target` at their defaults, `owner` the function for a `static` local. An array global has `leaves` empty; a structure global has `elems` empty, `rest` Zero, one `leaves` entry per `struct_object_leaves` leaf.

| `type` | `elems` (listed prefix, `rest = Zero`) | each entry |
|---|---|---|
| array of `bool` / enumeration | 0..count | `kind=Value`, `value` ("0"/"1" for bool), `init` as written; nothing else |
| array of data pointers | 0..count | `Null` (no target) or `Addr` (`target` a global that is NOT read-only, K12); `init` null |
| array of fn pointers (1D top array) | as today (record 0076 item 10) | unchanged |
| array of structures | 0..count | entry: `kind=Value value="0"`, no `init`/`target`/`elems`; `leaves` = one per `struct_object_leaves(element)` leaf, EVERY leaf (also those the braces leave out, as zero/null). A scalar leaf as a structure's (section 1 below); an array leaf (1D): `kind=Value`, `elems` = listed cells, `rest=Zero` |
| matrix (array of rows of scalars) | 0..count | row: `kind=Value value="0"`, no `init`/`target`/`leaves`, `rest=Zero`; `elems` = listed cells (0..M), each a scalar as above, function pointers included |
| array of 3 or more dimensions | refused | the mutable global refuses it too (`DepthSite::Static` closed [R probe `depth.dump`]) |
| array without initializer (static storage, internal linkage) | empty | `rest = Zero` [R dump `z`, `z2`] |

A **structure global**'s `leaves` entry (also a `static` local): scalar leaf as session 2's table 1b (`Value` / `Null` / `Addr`); **array leaf** `kind=Value`, `elems` = listed elements, `rest=Zero`, where an element is (a) a scalar (integer, character, bool, enumeration, data pointer null/addr; **NOT a function pointer: an array member of function pointers, 1D or a matrix, stays refused**), (b) for a matrix member, a row entry as above, (c) for a member array of structures, a structure entry as above (`aggregate_element` leaf). [R dump `mem2`]

**ELEMENT structures (of a top array or of a member array):** item 5's leaves (scalars, function pointers included; nested structures flattened) and array members that are ONE-dimensional arrays of integers, characters, `bool`, enumerations or data pointers. A matrix, an array of structures or a function-pointer array inside an element is refused. A pointer cell or leaf anywhere (row, element leaf, member array) is null or the address of a global that is NOT read-only (K12; Part P).

## 2. Every VIR expression that may name the block (everything else stays refused)
A **place** of block `G` is, and only is:
- P1: `GlobalAddr(G)` (type `Ptr(G.type)`);
- P2: `MemberAddr(place of a structure)`;
- P3: `ElemAddr(A, e)`, form `Subscript` or `Add`, where `A` is a place whose pointee is an array (the block itself, an array member, a row);
- P4: `ElemAddr(ElemAddr(A, 0, Subscript), e, Subscript)`, `A` as in P3 (the decay then the index).
`ReportAt` is transparent. Indexes `e` are walked as ordinary expressions.

**What the MUTABLE reader emits today** [R dumps] (your read-only reader may emit P3 where the mutable one emits P4, as the read-only structure reader does; both are accepted):

| Source | VIR |
|---|---|
| `T[i].x` | `Deref(MemberAddr(ElemAddr(T, i)))` |
| `T[i].in.y` | `Deref(MemberAddr(MemberAddr(ElemAddr(T, i))))` |
| `T[i].a[j]` | `Deref(ElemAddr(ElemAddr(MemberAddr(ElemAddr(T,i)), 0), j))` (P4) |
| `M[i][j]` | `Deref(ElemAddr(ElemAddr(ElemAddr(M,i):row*, 0), j))` (P4 over a row) |
| `M[i]` (decay), `&M[i][j]` | `ElemAddr(ElemAddr(ElemAddr(M,i), 0), 0 / j)` |
| `M` to a row parameter | `ElemAddr(M, 0)` of type row* |
| `s.m[i][j]` (matrix member) | `Deref(ElemAddr(ElemAddr(MemberAddr(S), i), j))` |
| `s.v[i].x` (member array of structures) | `Deref(MemberAddr(ElemAddr(ElemAddr(MemberAddr(S), 0), i)))` (P4 of a structure) |
| `s.b[i]` (member bool/enum/pointer array) | `Deref(ElemAddr(ElemAddr(MemberAddr(S), 0), i))` |
| `&T[i]`, `&T[i].x`, `T`, `T + i` | `ElemAddr(T,i)`, `MemberAddr(ElemAddr(T,i))`, `ElemAddr(T,0)`, `ElemAddr(T,i,Add)` |
| `p[i]` of a pointer array | `Deref<T*>(ElemAddr(p, i))`; `*p[i]` a second `Deref` |
| copy `struct S u = T[i];` | one `Deref` per scalar leaf, `Deref` per matrix cell, `ArrayCopy` source `MemberAddr(ElemAddr(T,i))` for each 1D array member |
| copy of a structure with a member array of structures | `Deref` of every leaf of every element, no `ArrayCopy` |
| copy through a member array element `struct In c = s.v[1];` | pointer local `copy_base = ElemAddr(MemberAddr(S), 0)`, then `ElemAddr(copy_base, 1)` (a local, not a place of `S`: position Arg) |

**Positions** (the place's POINTEE type decides):
| Position | Accepted |
|---|---|
| `Deref(place)` | pointee `bool`, integer/enum/fn, or data pointer. **A `Deref` of structure or row type is refused** (values are expanded). A bare `GlobalAddr` of an array or structure under `Deref` is refused |
| call argument; value of a pointer local (no cell, no ghost) | any place of P2/P3/P4 (element, row, member, array member) or a bare structure or scalar `GlobalAddr`. A bare array `GlobalAddr` is not produced and stays refused |
| `==` / `!=` with `Null` in code | a bare scalar or structure `GlobalAddr`, `MemberAddr` places (unchanged); **no element address** |
| `ArrayCopy` source | a `MemberAddr` place whose pointee is a 1D array of scalars (of an element too) |
| string root | a bare `GlobalAddr` of a 1D array of an 8-bit non-enum integer type only |

**Refused and staying refused:** `ElemAddr` over a scalar or structure address by name (arithmetic); `Sub` form; `ElemAddr` over an element address that is not `ElemAddr(A, 0)` (e.g. `(T + 1) + i`); any write (`Store`/`StoreE`/`ArrayZero`/`ArrayCopy` destination); `Return`/store of the address; a `?:` arm; `K == p`, `K - p`; an `Atom` whose subject is a place (any atom kind); a `Field` of a structure value; initial value of a global (`target`).

## 3. Contract restrictions (record 0075 item 11): where each is enforced [R check.cpp]
`old`, quantifier, `pure`-application argument, `decreases`: `ro_use_ok` (13346), called once for every place chain. `pure`/predicate/lemma body, bodiless contract, `main`'s contract: `ro_use_ok` too. A `pure` body/predicate/lemma that CALLS a holder: `read_only_rules` K6 (13662 ff.). An atom on a place: `ro_walk`'s `Atom` case (`ro_root` peels `ElemAddr`/`MemberAddr`). A callee with an owning atom over the parameter that receives a place: K5 (`ro_owns_param`, 13378, peels `MemberAddr`/`ElemAddr` down to the formal: `owns(p[1].x)`, `owns_range(&r[0][0], n)`, `owns_range(T, n)`, `owns_block`). An indirect call has no `callee` and K5 skips it: the lowering's `write` row refuses (unchanged).

## 4. Frozen locals of these shapes
`Var::frozen`, `Stmt::freezes`, `frozen_rules`' placement rules and `goto_problems` stand as they are [R: none tests a kind]. **`frozen_type` (check.cpp:5711) must learn** (it refuses an array of structures or of rows today, and a structure with such a member). I will accept exactly: a scalar; an array of scalars or of rows of scalars (matrix) or of structures whose object leaves are scalars or 1D arrays of scalars; a structure whose leaves are scalars or arrays of the three kinds above. No `owning`/`ref_to_uninit` leaf; (element leaf arrays of any scalar; a lone frozen structure local with a function-pointer array member stays item 2's, unchanged); **a cube (`const int c[2][2][2]`) and an element with a matrix member stay refused** (the encoder must refuse them too: the automatic mutable reader accepts them, so a widened `const_array_gate` must not). il-analyst-L: `fz_arr_T`, `elem_leaf_perm`, `row_perm`, `mat_perm` cover these, or tell me which shape to take out.

## 5. Who holds: unchanged
`read_only_holders`: every function with a body (not `pure`/predicate/lemma) whose body or contract names the block, and their callers; the entry holds all.

## 6. Silent traps in `check.cpp` / `vir.cpp` (read-only or frozen path that assumes one dimension, integer elements or scalar leaves)
| Place | Assumption | State for a new shape |
|---|---|---|
| `check.cpp:13001` `ro_array` | `type.is_array()` of anything | **silent**: a struct array or matrix passes every "array" test below |
| `13054-13066` `ro_bare_ok` | array → `Root` | **silent**: string root offered for any array (the string rule at ~13890 does require an 8-bit element, so fail closed) |
| `13432-13449` `ro_walk` `ElemAddr` | accepts `ElemAddr(K, e)` under Read/Arg whatever the element | **silent**: `Deref(ElemAddr(T, i))` of structure type would pass K2 |
| `13036-13050` `ro_member_ok` `CopySrc` | any array member | silent for a matrix/struct-array member (lowering's array copy is for scalar cells) |
| `13015-13028` `ro_member_of` | chain of `MemberAddr` ending in a bare structure `GlobalAddr` | loud: `T[i].x` (an `ElemAddr` below) is refused |
| `13452-13456` `MemberAddr` case | ditto | loud |
| `13444` `ElemAddr` over an `ElemAddr` | `ro_walk(e->a, No)` | loud: matrices, P4 refused |
| `13101-13164` `ro_k1` array branch | integer element, `Value` cells | loud |
| `13289-13344` `ro_array_member_problem` | 1D integer/char | loud |
| `13199-13286` `ro_k1_struct` scalar/array split | no aggregate element | loud |
| `13662 ff.` `read_only_rules` | walks `elems[].init`, `leaves[].init` ONE level | silent for a row's or element leaf's `init` (an initializer cannot name state; I make the walk recursive) |
| `5704-5735` `frozen_type` | scalar elements and leaves | loud |
| `vir.cpp` | no element-type dereference of a read-only global | none [R grep] |

## 7. Decided by the orchestrator (record 0078 item 7)
Q1: element structures may have 1D array members of `bool`, enumerations or pointers. Q2: function-pointer cells only as an element structure's scalar leaf and as a matrix's cells; never as an array member (const structure or element). Cube (also as a local) and an element with a matrix member: refused with texts of their own.

## 8. Self-test texts
`il-analyst-v/selftest.md` (after the rules).
