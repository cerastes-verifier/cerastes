# T-A, `src/backend/encode.cpp` (edg-backend, session 1; base `104d615009`, lines of that file)

Read only, plus encoder-only probes (`--cerastes_verify_selftest=silicon_timeout`: no Silicon) with the frozen
base, in `edg-backend/probes/` (`gen.py`/`out.txt` single reads, `gen2.py`/`out2.txt` member arguments,
`gen3.py`/`out3.txt` global and static arguments, `ga.il`, `sl.c`, `pred.c`). The probes show what the encoder
accepts or refuses, not what the lowering frames.

## 0. Outcome against the T-A table

- No outcome outside the table. The survey's descriptions still hold at today's lines (S15 and the pin move
  moved the lines; no function of §1's encode.cpp list was renamed, split or removed).
- **One reader the surveys do not name:** `forall_parameters` (16185), which collects the parameters named in
  the arguments of the quantifiers of a callee's `requires`. It reads the ARGUMENTS, not the class key, so it
  is not a Part K change; it matters for F2 (below).
- **One fact new to the record (probe):** a static-storage member array (`gs.a`, `gs.t.a`, `gv[1].a`, a `static`
  local structure's `ss.a`) as a `pure` APPLICATION's argument is **folded to an address constant**
  (`enk_constant`, `ck_address` with a `subobject_path`; `ga.il`), so `array_member_of_decay` misses it and it
  gets another diagnostic. As a QUANTIFIER's argument (variadic, no conversion) the decay node stays and the
  member text is given. Both reject today (fail closed). Survey-gates point 10 is thereby confirmed for
  applications. It matters only if F2 ever takes a global or static structure's member.

## 1. Walkers and readers of the class key (Part K)

The encoder's key is (argument index, constant of the index). Item 3 keeps the limits between SLOT classes and
makes two leaves one class, so **the encoder's walkers need no path: each only has to see through the member
steps** `Deref(MemberAddr*(ElemAddr(ForallArg, i±c)))`. One helper (the element step under a read, or null) used
by the three that match the shape covers it. Inert in Commit 1: no `ForallArg` of a structure pointer exists
(`read_forall_function` refuses the parameter), so no `MemberAddr` can stand there; V-0 holds by construction.

| Function | Line | Today | Part K | Later |
|---|---|---|---|---|
| `forall_classes_in` | 28681 | collects (arg, c) of `Deref(ElemAddr(ForallArg))` | peel member steps | Commit 2: the 8-set count needs the leaf paths per slot class (a new collector, or a path added here) |
| `forall_class_order` | 29130 | same pattern, order of first reads | peel member steps | - |
| `forall_widened_read` | 29162 | value-preserving `Convert` over a plain element read | peel member steps (else a `short` leaf is "arithmetic" in loops and checks) | - |
| `forall_multi_class_why` | 28707 | compares via `forall_classes_in`; a heap-reading guard only with 2+ classes | follows from classes_in; no edit of its own | - |
| `forall_later_class_arithmetic` | 29180 | compares via class_order and widened_read | follows; no edit of its own | - |
| site checks | 29558-29590 | `read_classes == 0`; `classes.size() > 1` | none | Commit 2: the 8-set diagnostic here |
| `read_classes` counter | 2350-2361, 2954-2965 | counts element steps whose index names the bound variable (member reads included) | none | - |
| `forall_loop_body_ok` | 29068 | mirrors the shape: `Deref(ElemAddr)` / `Deref(ForallArg)`; any other `ElemAddr` is "used as a value" | none (gate: a member read is refused earlier) | Commit 3: a member-chain branch; `in_check` unindexed test; the pointer-element test at 29079 already covers a pointer leaf in a `check` |
| `old_element_in_quantifier` | 28148 | `a` must be exactly `ElemAddr(ForallArg, Bound)`, leaf int or bool | none | Commit 4: member steps over it; `is_subscript_node(in)` also has to admit the member node |
| `forall_body_ok` | 28998 | whitelist without `MemberAddr` | none | Commit 2: add `MemberAddr` (see §2: with a base test) |
| `same_value_tree` | 17915 | compares `arg_index` and `index` (member number) | not a class reader | - |

(The plan says "the encoder's five walkers": classes_in, class_order, widened_read, multi_class_why,
later_class_arithmetic. Only the first three have a pattern to edit; the last two follow.)

## 2. F1a / F1b gates (Commits 2, 3)

| Function | Line | Today | Change |
|---|---|---|---|
| `read_forall_function` | 28841; test 28949-28959 | strips pointers; leaf `bool` or integer | C2: admit a pointer to a structure that `range_element_reason`/`struct_element_pointee_reason` (2521) accepts; other refused types re-point to M8 |
| `contract_element_address` | 2020; struct + ForallArg 2189-2196 | refuses | C2: lift; the element-step marked rule (2365) resolves a ForallArg to its argument, then needs a bare `Formal` (8930-8945) |
| `contract_struct_element_base_ok` | 25463; used 25564 | `Formal`, global array or member chain | C2: admit `ForallArg` |
| `contract_place_address` | 25450 (`eok_subscript` arm 25552-25570) | a member read reaches the element here; `contract_member_read` 35543 applies `reject_marked_read(vir::member_root(a))`, and `member_root` peels `MemberAddr` only, so under a binder it stops at `ElemAddr` | C2: the by-root marked rule for a member step (item 4, 1963) peels to the argument's root; either here or in `reject_marked_read` 8930 |
| `forall_body_ok` | 28998 | no `MemberAddr` | C2: admit `MemberAddr` only over an element of a ForallArg or `*`ForallArg. `p->x` on a ForallArg takes `contract_place_address` 25400-25416 (`root->kind == ForallArg && x != root`: "a place reached through a load"), so 2's unindexed `p->m` needs that arm opened for a pure member chain |
| `element_base` | 2643; struct under binder 2835-2842 | refuses | C3 |
| `subscript_address` | 2863; loop-clause struct rule 2917-2938 (`!named_local` -> `struct_range_carried`) | | C3: resolve a ForallArg base to the site's argument first |
| `struct_range_carried` | 2571 | needs a `Local` parameter copy; a ForallArg gives false (a misleading text) | C3: same resolution |
| `forall_base_ok` / `forall_deref_ok` | 28541 / 28575 | contract: argument root a `Formal`; code: local pointer not address-taken, or named array | F1: none. F2/F3: below |

`forall_loop_body_ok` and the check-mode pointer refusal: see §1.

## 3. F2 / F3 (member and global arrays; Commits 5, 6)

| Function | Line | Today | Change |
|---|---|---|---|
| `reject_named_array_in_contract` | 1717 | member arrays in every position; global arrays in contracts (also `const` ones) | C5: lift globals; **add the `const` refusal to the contract path** (today only the `!contract` paths refuse `const`: 29418-29426, 16833-16840); **refuse when `cx_.pure_fn != nullptr`** (set for a pure contract at 12320 and body at 16087). C6: lift members for the accepted roots |
| `forall_site_read` | 29252; named array 29407, 29410-29460; `expr(use)` 29461-29481 | code: a named array collapses to `AddrOf`/`GlobalAddr`; a member decay goes to `expr` -> `member_array_decay` | C5: the global branch also in a contract. C6: a collapsed branch for `array_member_of_decay(use)` BEFORE `expr(use)` (never `member_array_decay`'s `ElemAddr(.,0)`); element type test as for named arrays |
| `application` | 16613; named array 16813, 16815-16875; `bare` 17117-17122; quantified-arg reads 17106-17114 | same split; `bare` = `Formal` (contract) or local/named array (code) | C5, C6: the same collapsed forms, and `bare` widened for them. The quantifier-in-`requires` path needs nothing for a collapsed argument (it reads no memory, 17107) |
| `forall_parameters` | 16185 | parameters named in the callee's quantifier arguments must be bare at a call | C6: with `p->a` inside a callee's quantifier, `p` enters this set: `&s` as that argument is then refused (16778-16789). Fail closed; note it in the pins |
| `member_array_decay` | 3468 | refused in a contract and under a binder | C6: only as the message's home; the argument no longer reaches it |
| `forall_base_ok` | 28541-28571 | root test above | C5: contract root may be `GlobalAddr`. C6: contract root a member chain over a `Formal`; code root a member chain over a local structure or a non-address-taken pointer |
| `forall_deref_ok` | 28575-28592 | refuses `*a` for a code array only | C5/C6: refuse `*a` of an F2 or F3 argument in every position (item 6): today's test would pass a contract `GlobalAddr` |
| `count_text` | 26549 (`index_text` 1906) | no case for `GlobalAddr`/`MemberAddr`: "..." | C5/C6 (item 12): name them; add cases for those nodes only, so no existing text changes |
| `reject_marked_read` | 8930 | a ForallArg resolves to a bare `Formal` argument | C6: by root for F2's member argument (`p->a` with `p` marked would pass today's test) |
| `offset_argument_form` / `_ok` | 28460 / 28490 | `p->a + 1` is an offset form whose root is not accepted | stays M8; C6 re-points the text |
| `loaded_read` 16342, `value_reads_memory` 16224 | | both skip `Forall` | F3 and A1 need the explicit `pure_fn` refusal at the site (above): these two will not see them |

A predicate cannot hold a quantifier today (probe `pred.c`): no exclusion needed there.

## 4. A1 (a count that reads memory; Commit 7)

| Gate | Line | Change |
|---|---|---|
| `++cx_.no_read` around a trailing argument | 29461 | stays (it refuses applications) |
| "reads memory or names `cerastes_old`" | 29490-29497 | only for pointer parameters; keep `mentions_old` for all |
| refusal of the parameter used in an index or under `cerastes_old` | none today | new walk of the encoded body for `ForallArg k` below an `ElemAddr`'s index or an `Old` (`vir::reads_heap` does not see through a `ForallArg`) |
| application's arguments for a quantified parameter | 17106-17114 | unchanged (item 8) |
| pure function's own contract or body | - | refuse by `cx_.pure_fn` |

A `cerastes_strlen` count is accepted today (probe `sl.c`): not an A1 form.

## 5. F2's roots per mode: what the encoder accepts TODAY

Single read `X.a[1]` (`edg-backend/probes/out.txt`):

| `X.a` | contract | invariant | `check` |
|---|---|---|---|
| `p->a`, `p->t.a` (bare parameter) | yes | yes | yes |
| `u->a` (pointer local, not address-taken) | - | yes | yes |
| `u->a` (pointer local, address-taken) | - | yes | yes |
| local structure `s.a`, `s.t.a` | - | yes | yes |
| by-value parameter `s.a` | yes | yes | yes |
| local array element `v[1].a` | - | yes | yes |
| global structure `gs.a`, `gs.t.a`; global array element `gv[1].a` | yes (with `owns`) | yes | yes |
| loaded `p->q->a` | yes | yes | yes |

So the encoder refuses no root of a single read. **Which are framed is the lowering's (il-analyst-L).** Item 6
limits F2 to member steps only (no load, no index): `p->q->a`, `v[1].a`, `gv[1].a` are out whatever the
framing; address-taken `u->a`, by-value `s.a` in a contract and `gs.a` are decided by item 6 and the framing
answer. The encoder has no rule that needs a bound variable for any accepted root: each is a widening of a root
test (`forall_base_ok`, `bare`), so **the bound-local form is not needed for the encoder's sake**.

As the ARGUMENT today (`out2.txt`, `out3.txt`): every member root is refused in all three positions. Global
array `g` as an application's argument: accepted in a `check` (`int *` and `const int *` parameters; the
decay constant is seen through by `decayed_array_variable`, 1784), refused in a contract by name. The global
decay of a MEMBER is folded and not seen through (§0).

## 6. Pointer leaf

The encoder has no value rule that stops a pointer (or function pointer) member of an accepted element
structure. In a `check`, 29079 (`in_check && x.type.is_ptr()`) refuses any pointer-typed read, the leaf
included (its text says "an element": C3 may re-word it). Under `cerastes_old` in a loop invariant, 28220 asks
int or `bool`. Whether check.cpp's value rules admit one in a contract is il-analyst-V's.

## 7. Messages seen in passing (no action proposed)

In a contract the member spelling in "of the array member `a`" drops the base (`p->a` reads `a`; `gv[1].a`
reads `a`), since the base is an `enk_param_ref` or a subscript. T-F's raw texts hold the baseline.
