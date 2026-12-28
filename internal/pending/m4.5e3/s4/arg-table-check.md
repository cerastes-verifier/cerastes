# Checker rules the F3/F2 arguments meet (il-analyst-v, phase 1; read only, at abeeeb3ef8). Shape: vir-shape.md.

## One new predicate (check.cpp; offered in vir.h if il-analyst-l wants it for `is_named_array`)
`member_array(a)`: `a` is a chain of `MemberAddr` only, `a->type` = `ptr(Array(E,N))`, `E` a bool, integer, enumeration or
accepted pointer (not a structure, not an array).
`array_argument(a, ctx)` (the NEW forms only; each root by name), all under `fn_ && !fn_->pure && !fn_->predicate`:
- contract (`Requires`/`Ensures`): `a` is `GlobalAddr` of an array global with `!read_only && owner == nullptr`; or
  `member_array(a)` with chain root `Formal` (pointer) or `GlobalAddr` of a structure global, `!read_only && owner == nullptr`.
- code (`Annot` and `(in_invariant_ && !in_keeps_) || in_check_`): `member_array(a)` with chain root `AddrOf` of a
  structure local that is not frozen (`Var::frozen`: a `const` local or by-value parameter is a `const` structure),
  `Local` pointer variable not address-taken, or `GlobalAddr` of a structure global `!read_only`.
  (`Result`, `Deref`, `ElemAddr`, anything else: no.)  Named global/local arrays in code stay `array_of_named`'s.

## Rules, in order
| rule | today | will accept | stays refused (checker message; the encoder's tag comes first) |
|---|---|---|---|
| `array_of_named` | `AddrOf` array local, `GlobalAddr` array global | unchanged (`apply`, `forall_loop_base` call it) | |
| `array_decay_of` (ForallArg type rule) | ptr param against a named array | also `member_array(arg)` of the same element | other types: "whose type is not the argument's" |
| `forall_loop_base` | Local ptr not address-taken, named array | unchanged; `forall_shape` also asks `array_argument` | |
| `forall_arg_root` | strips one non-`Sub` `ElemAddr` | unchanged | |
| `forall_node`, per argument | offset rules; `array_addr_ok_` for a named array in code; count rule; `expr`; no heap read/`old`/cell | an `array_argument`: `array_addr_ok_` (+ `mark_contract_place` in a contract) | NEW at the argument: its root (`forall_arg_root`) is a member array, or (contract) a global array, and it is not `array_argument` (an offset `&g[1]`, `p->a + 1`, `&p->a[0]`; `p->q->a`, `r->a`, `v[1].a`, `p[1].a`, a member of structures, `const`, a `pure` contract): "record 0082 items 1, 6, 7 ... M8" |
| `forall_shape` base test | contract: `Formal`; code: `forall_loop_base` | contract: or `array_argument(q.args[k])`; code: or the same | the existing two texts, unchanged |
| `forall_shape`, `read.elem == nullptr` (`*a`, `a->x`) | code: refused unless root is `Local` | as today | NEW: also refused in a contract where the argument is an `array_argument` (same text, "`*p` in the body of a quantifier of an array argument") |
| `forall_shape`, member-read rule in an invariant; `in_check_` unindexed | on `Local` roots / any | unchanged | |
| `forall_member_read`, `forall_classes_in`, `first_class`, `widened_read`, `multi_class`, `trigger_sets` | by the `ForallArg`, not the argument node | unchanged (F3 structures pass them) | |
| `marked_reads` (quantifier body) | empty path: `arg` is `Formal k`; member path: `forall_arg_root(arg)` | empty path with `member_array(arg)`: `member_chain_root(arg)` (item 4: F2 goes by the ROOT) | marked `p` read through `p->a` in `requires`/`decreases`: the existing text |
| `Deref` rule (contract) | body reads root at `ForallArg` | unchanged | |
| `MemberAddr` contract root | `Formal`, `GlobalAddr`, `Result` in `ensures`, or an admitted member step | unchanged (the `r->a` argument passes it; `array_argument` refuses it) | |
| `ElemAddr` contract rules | base must be a `Formal` unless a read operand | unchanged: `&g[1]`, `gs.a + 1` keep "address of an element ... over a base that is not a pointer parameter" | |
| `GlobalAddr` | static local only in its function / `ok_globals_` | unchanged | |
| `contract_struct_element` | reads only | not met by an argument | |
| `apply`: walking the argument | `array_addr_ok_` for a named array in code | also an `array_argument` for a NAMED parameter | |
| `apply`: type/decay | `decay` = code and named array | also `array_argument` with `named.count(k)`, `!getter`, element == param pointee | "is ..., the parameter is ... (convert it)" |
| `apply`: the `named` root test | contract: `Formal`/result/...; code: `Local`, `cell_place`, `array_of_named` | `!getter && array_argument(a, ctx)` (the ARGUMENT itself, so no offset); `ctx` excludes `in_once_invariant_`, `in_old_value_`, `in_keeps_` | the existing text, extended with "a global array that is not `const` or a member array of scalars" (substring "is not a parameter of the function" stays: cases43 `e2c4b_rej_apply_global_in_contract`, text only) |
| `apply`: `quantified` names `k` | heap-free check only | see item 10 below | |
| `new_form_rules`, `str_count_root`, `reads_cell`, `reads_heap` | | not met (no pointer arithmetic, no count, no read) | |
| `address_argument_rules` (`s.a` puts `AddrOf(s)` in `addresses_seen_`) | as `s.a[0]` today | unchanged | |
| vir.cpp `collect_quantified_formals` | the callee's formals in its `Forall` arguments | unchanged | |
| vir.cpp `quantified_callee_offset` | `ElemAddr` arguments only | unchanged | |

## Item 10: a quantified `requires` clause of the callee at an F2/F3 argument
- `collect_quantified_formals` needs nothing: it reads the callee's formals; `apply` already has them (`quantified`).
- `quantified_callee_offset` should NOT change: it has no context, and a named global array in a `check`/invariant with a
  quantified callee is today's accepted code.  The by-name refusal belongs in `apply`, where `ctx` is known.
- The lowering (`apply_site_forall`) substitutes the argument into the callee's `Forall` and lowers it as a written one;
  that site quantifier is NOT re-checked by `forall_shape`.  So BUILD needs in `apply`, for each `k` named by a
  quantified clause and given an `array_argument`: (i) every `Forall` argument of the callee's `requires` that mentions
  formal `k` IS `Formal k` (a clause over `a + 1` would be an offset member array, not built); (ii) no `Unindexed` read
  (`*a`, `a[0]`) of that argument in the clause's `E` (item 6); else refuse.  PIN is one line: refuse
  `quantified.count(k)` for an `array_argument`.
- Recommendation: build with (i) and (ii) if il-analyst-l's lowering and a T-S fixture carry it (record item 10); else pin.
  The orchestrator / il-analyst-l to say which before I write it.

## For edg-backend: every checker refusal a user can reach needs an encoder refusal in front (tags: today's, probed with `probes/*.c`)
Part F3 (Commit 5); form, position, expected tag:
- `const` global array as argument of a quantifier or application, `requires`/`ensures`: `unsupported_annotation` (today's "a `const` array as such an argument" text).
- global array as argument (quantifier or application) in a `pure` function's `requires`/`ensures`: `unsupported_annotation`; application in a `pure` body: `unsupported_annotation`.
- `&g[i]` as argument (quantifier or application), contract: `unsupported_expression`, already refused today at the expression (no change).
- `g + c` as argument, contract: `unsupported_expression` (pointer arithmetic), today's (no change).
- `*a` in `f` where `a` is a global array of a contract's quantifier: `unsupported_annotation` (as code's "`*p` of a quantifier's array argument (write `a[0]`)"; `quant_deref.c` today stops earlier).
- application, contract: a global array for a pointer parameter the callee does NOT name (`pick(g, 0)`, where `pick` reads nothing): `unsupported_annotation` (record item 10 opens named ones only; the checker refuses it).
- ITEM 10, CHANGED 2026-12-28 (ruling; F2 tree X; your `quantified_parameter_bare_and_indexed` needs the same test): a callee's quantified `requires` at a whole array
  (global or member) is accepted where every argument of the clause that mentions the formal is the bare formal and no read of it in the body is `*a` or `a->m`;
  `a[0]`, `a[n - 1]` are ACCEPTED in a contract and a loop invariant.  At an application in a `check` every read at an index without the bound variable stays refused
  (`a[0]` too): a written quantifier of a `check` refuses it, and the lowering stops with an internal error on such a site quantifier (that one is older: a named
  array, at abeeeb3ef8: S/il-analyst-v2/probes/chk0.cpp, exit 3).  So your test needs the site: in a `check`, refuse any unindexed read.
- `p->x` (no index) over a global array of structures in a contract's quantifier stays refused (ruling of 2026-12-28; record 0082 item 6): `unsupported_expression`
  by the encoder today (probes/arrow.c); `p[r].x` is accepted.
- getter applied to a global array, contract: `unsupported_annotation`.
- `static` local array in a contract: not reachable (the name is not in scope there).
Part F2 (Commit 6), checker FINAL in X (S/f2-wt), no change since this list was written.  Accepted, and nothing else: an array member of bools, integers, enumerations or pointers, the argument being the
bare member (no offset, no `&p->a[0]`), in a function that is no `pure` function and no predicate:
- `requires`/`ensures`: root a pointer parameter to a structure, or a named global structure that is not `const` (no `static` local);
- loop invariant and `check` (not `CERASTES_KEEPS`, not a `do ... while (0)` invariant): root a local structure that is not `const` (a by-value parameter's copy too),
  a pointer variable that is not address-taken, or a named global structure that is not `const` (a `static` local included).
Every other form, position: expected tag (today's refusals stay; the checker refuses each, so each needs an encoder refusal in front):
- `p->q->a`, `r->a`, `v[1].a`, `p[1].a`, a by-value parameter's `s.a` in a contract, a local's `s.a` or a `q->a` of a local in a contract: `unsupported_annotation`/today's.
- `p->a + 1`, `&p->a[0]`, `&s.a[1]` as the argument (quantifier or application, contract or code): today's (`unsupported_expression` or `unsupported_annotation`).
- a member array of structures; of arrays (a member matrix or its row): `unsupported_annotation`.
- a member of a `const` structure, through a `const` by-value parameter or `const` local, a `const` member: by the C type; the checker sees only `Global::read_only`
  and `Var::frozen`, the rest is yours.
- in a `pure` function's contract or body, a predicate: `unsupported_annotation`.
- `*a` in `f` over a member argument (quantifier): `unsupported_annotation`, contract and code.
- a marked parameter `p` whose `requires`/`decreases` (or an `ensures` where its flag is not promised) reads through `p->a`: today's marked-read refusal.
- `cerastes_old(a[k])` over a member argument in a loop invariant: the existing refusal of `old_in_invariant` ("not a pointer parameter ...").
- application: a member array for a parameter the callee does not name; a getter: `unsupported_annotation`.

## Self-test cases (src/viper/selftest_cases113.inc; V = verifies, F = fails at its own row)
`fqg_*` (F3), two members of structure, three elements:
1. `fqg_requires_reads` V, caller passes a negative element F `precondition`.
2. `fqg_ensures_filled` V; writes -1 F `postcondition`.
3. `fqg_no_atom` F `permission`; the same with `reads(g)` V.
4. `fqg_past_bound` (count 4 over `int g[3]`) F `permission`; count 3 V.
5. WORST: `fqg_not_formal0` formal `p` (number 0) has `forall(p)`; `ensures forall(g)` F; with `requires forall(g)` V.
6. `fqg_two_globals` fact over `g`, claim over `h` F; over `g` V.
7. `fqg_keep_reads` `reads(g)` keeps the clause V; `owns(g)` then write -1 F.
8. `fqg_struct_leaf` struct global, `p[i].x`/`p[i].y` V; claim over `y` from a fact over `x` F.
9. `fqg_two_struct_globals` F/V as 6.
10. `fqg_app_requires` `first(g,3)` V; wrong value F `precondition`.
11. `fqg_app_ensures` `sum(g,3)` V; F `postcondition`.
12. `fqg_app_no_atom` F `permission`.
Refusals (`rc`): `fqg_rej_pure_contract`, `fqg_rej_pure_body`, `fqg_rej_read_only`, `fqg_rej_offset`, `fqg_rej_deref`,
`fqg_rej_app_offset`.  (About 20 cases.)

`fqa_*` (F2):
1. `fqa_member_requires` `owns(*p)`, `forall(p->a)`, fill V; F `postcondition`.
2. `fqa_member_keep` `reads(*p)` V; `owns(*p)` + write F.
3. WORST: `fqa_not_formal_of_member_number` `S{int pad; int a[3]}`, formals `(S* p, const int* q)`: member number 1 = `q`'s;
   fact over `q`, claim over `p->a` F; fact over `p->a` V.
4. `fqa_two_structs` fact over `p->a`, claim over `r->a` of another parameter F; V with both.
5. `fqa_element_one` `p[1].a[0]` claimed from `forall(p->a)` F `postcondition`; `p->a[0]` V.
6. `fqa_two_members` `p->a` / `p->t.a` under one claim F; V.
7. `fqa_range_only` `reads_range(p,1)` alone does not frame `p->a` F `permission`; `reads(*p)` V.
8. `fqa_global_struct` `gs.a` under `reads(gs)` V; none F `permission`.
9. `fqa_check_local` `s.a` in a `check` V; write -1 F `check`; unwritten F `uninitialized`.
10. `fqa_inv_local` fill `s.a` with invariant V; F `invariant-preserved`.
11. `fqa_check_pointer` `q->a` V; F.
12. `fqa_past_bound` count 4 in `check` F `out-of-bounds`; in an invariant F `out-of-bounds`.
13. `fqa_app_ensures` `sum(p->a,3)` V; F `postcondition`; no atom F `permission`.
14. `fqa_app_check` `sum(s.a,3)` V; F `check`.
Refusals: `fqa_rej_loaded` (`p->q->a`), `_result`, `_element` (`p[1].a`), `_offset` (`p->a + 1`), `_struct_member_array`,
`_pure_contract`, `_marked` (marked `p`, `requires` reads through `p->a`), `_deref`, `_const_global`, `_quantified_callee`
(while pinned).  (About 25 V/F.)
