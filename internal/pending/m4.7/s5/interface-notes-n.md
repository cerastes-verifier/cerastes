# Interface notes, Part N1 (record 0076 items 13 to 16). il-analyst-c

Tree read: `n1-wt` at `3e427fa6` (snapshot q1). Find sites by function name; line numbers are of that tree.
"Place instance" = a user predicate's instance over `*n`. Read `il-analyst-c-report-1.md` first: the two-instance
decision (section 6) is open.

## 1. What the IL holds [R] (`il-analyst-c/probe/il.c`, `idx.c`, `ref.cpp`; `--il_display`)
| C source | IL of the argument |
|---|---|
| `nodes(*n)`, `cerastes_owns(*n)` | `eok_indirect(enk_param_ref 1)` (both; the atom builder makes `Atom(Owns, Formal)`) |
| `nodes(*&*n)` | the same node: accepted as `*n`, harmless |
| `nodes(n[0])` | `eok_subscript(param_ref, constant)` |
| `nodes(*(n + 0))` | `eok_indirect(eok_padd(param_ref, constant))` |
| `node *&r`: `nodes(r)` | `eok_ref_indirect(param_ref)`; today `unsupported_type` at the parameter |
| `f(&v->next)` | `eok_address_of(eok_points_to_field(enk_variable v, enk_field next))` |

So the encoder identifies a place instance **on the IL**: after `peel_place`, `eok_indirect` (never
`eok_ref_indirect` or `eok_subscript`) whose one operand is `enk_param_ref`, the parameter of a pointer type whose
pointee is exactly the predicate's parameter type. Do not identify it from the VIR alone: whether `n[0]` reads as
`Deref(Formal)` I have not checked.

## 2. What the VIR receives
| Item | VIR |
|---|---|
| N1 instance | `Instance{callee = P, a = Deref(Formal k)}`; `a->type` = `P.params[0]` (`T *`), the formal `T **`; `a->c_text` "*n", instance text "nodes(*n)" |
| N1 atom | `Atom(Owns, Formal k)`: top-level conjunct (`AtomSite.guards` empty, `path`, `via` empty), same list, earlier |
| N2 getter | `Apply(g, {Deref(Formal k)})`, `SeqLen` of it, `OldValue(Apply(..))` in an `ensures` |
| N2 measure | `decreases_ = {SeqLen(Apply(g, {Deref(Formal k)}))}` (or the int getter's `Apply`) |
| N4 argument, passed on | `Local v` (unmarked, address not taken): as today |
| N4 argument `&v->m` | `MemberAddr(Local v, index m)`, under `Convert`/`ReportAt` as today |

"Earlier" (item 13): `AtomSite.clause < InstanceSite.clause`, or equal and `met_before(clause.expr, atom, instance)`
(`vir.cpp:3367`). In the encoder the same order is the conjunct order at `encode_contract`'s `admitted_instances`
loop (`conjuncts_of`, about 10955): collect the unguarded `cerastes_owns(*n)` parameters per list as the conjuncts and
clauses go, and ask that set in `predicate_use`.

## 3. Encoder sites (`src/backend/encode.cpp`; not mine)
- `contract_instances_of` (14646): skips every argument that is not `enk_param_ref`, so a place instance is invisible.
  Add the `eok_indirect(param_ref)` form with a flag `place`. Then, caller by caller: `getter_instance_params` (14693),
  the direct-form check (about 15155) and `negated_forall_context` must ignore `place` entries (they stay refused);
  `requires_hold_instance` (14575) takes `Deref(Formal)` and matches `place` entries only for it.
- `predicate_use` (12849): admit `Deref(Formal)` when `owns(*n)` is earlier; a key of its own in `instance_args`
  (for instance `-2 - k`), never `k`.
- `encode_contract`, the atom-beside-instance rule (11042): exempt exactly those `Owns` atoms.
- `application` (14400 to 14430): the "neither a pointer parameter" branch admits `Deref(Formal)` when the function
  holds the place instance; `old_value_form` (about 15455, "not a bare parameter") the same.
- `instance_call_stands_alone` (13157): `&v->m` only for an argument whose parameter has a place instance; write it
  as its own test, not inside `instance_call_argument_ok` (the loop-invariant path calls that one).
- Unchanged: `loop_instance`, `fold_statement` (refuse `*n` already). `cerastes_unfolding(P(*n), E)` stays refused.

## 4. `check.cpp` rules (mine)
| Function (line) | Change |
|---|---|
| `instance_argument` (4385) | contract branch: `Deref(Formal k)`, user predicate (`!list_predicate`), ctx `Requires`/`Ensures`, `k` unmarked and not `restrict`, function verified and not `pure`. Every other loaded pointer keeps the final `else` |
| `instance_rules` (4938) | atom rule: skip an `Owns(Formal k)` atom with no guard when the same list holds a place instance over `k` later; a place instance without one is an error; key `{-2 - k, -1}` in `seen_*`, never `i.a->index`; the block-atom loop unchanged |
| `instance_call_rules` (4846) | `MemberAddr(Local v, m)`: `v` `pointer_var_unmarked`, `m` a pointer member neither `owning` nor marked, and the callee's parameter at this position has a place instance |
| `old_value_node` (4702) | argument `Formal` or `Deref(Formal)` with a place instance in the `requires` (the loop-invariant half stays `Formal`) |
| `apply` (12396, the `named` test near 12575) | root `Deref(Formal k)`: allowed for a getter's instance argument, `a == root`, when the function holds the place instance for that predicate |
| `getter_measure_rules(const Clause&, ..)` (12792) | `held` also for `Deref(Formal k)`: a place instance of the `requires`, `k` not in `assigned_params` |

N6, who answers: another loaded place (`s->head`, `**pp`) = `instance_argument`'s final `else`; `n[0]` = the encoder
(section 1); loop invariant = `instance_argument`'s `Local` rule; `check` = the position test of `predicate_use`;
beside `reads(*n)` = the atom rule (only `Owns` is exempt); list predicates over a place = the `!list_predicate` test;
predicate loop beside `owns(*n)` = 0070 item 11's "permission atom" rule (about 12903); `fold`/`unfold` of `*n` =
`instance_argument`'s statement branch; `&x` = `instance_call_rules` (no `AddrOf`).

## 5. `lower.cpp` (mine)
| Function (line) | Change |
|---|---|
| `instance_arg_value` (10319) | `Deref(Formal k)`: `cell_value(env.formals[k], a->type)`, read where the rows stand |
| `instance_arg_text` (10345) | at a call: `v->m` for `&v->m`, `*n` for a variable |
| `instance_call_rows` (10779) | accept `arg_node` = `Deref(Formal)` (today: internal error); then the separation rows, before the held rows; `call_atoms` already stands earlier (20245, 20248) |
| `instance_returns` (10919) | separation rows; then the held rows over the value now; then per place instance a snapshot `ex := n.v` in `fn_.snapshots` (as `list_exm_`) |
| `predicate_leak_rows` (24708, the user branch 24852) | exempt and bound (`<= write`) the snapshot, never a re-read of `n.v` |
| `getter_frame_rows` (11062) | application argument `Deref(Formal)` (today: internal error) |
| `instance_node` (10209), `instance_in_view` (35246), `apply_node` (35663), `old_value_node` (10293), measures (34530) | no change expected: they lower `*e.a` as a term (S62 (c) points 1, 4; my `fp` fixture) [I] |
| unchanged | the getter-only sites keyed by `Formal` (34850, 35377, 36040, `wf_method` 37082 to 37691): they read a getter's or a function's own bare-parameter instances. Check at build that 37636's nullable guard is not wanted for a place |

Separation row (item 16; report 1 adds the cross pairs): per place `n` of the clause list and per instance value `v`
(its own, and every other one): `assert v != null ==> lvloc(block_of(v)) != lvloc(block_of(n))`, category
`permission`. `lvloc`, not `block_of` (`separation_rows` at 10754 is the list predicates' and compares `block_of`).

## 6. Two instances in one contract (report 1): the branch to build once decided
- **Open:** `instance_rows` (10656): at `InstMode::Call` and `Return`, a pair of one nullable user predicate, exactly
  two, at least one a place: the later's held row is 0074 item 10's counted one and the pair has no `!=` row (today's
  `counted_pair` is consulted only `at_loop`). `predicate_leak_rows`: the counted bound
  `perm(P(a)) <= (a == b ? 2*write : write)` over the two exempted values. Message: "needs `nodes(*a)` and
  `nodes(*b)`, held once each (twice when both are for the same empty object)".
- **Refuse:** `instance_rules` and `predicate_use`: a clause list with a place instance holds no other instance.

## 7. Self-test cases I will write (`src/viper/selftest_cases85.inc`; 84 is taken)
Verify: `place_instance_filter` (recursion, sequence measure, getter and old value in the `ensures`),
`place_instance_member_addr` (caller passes `&s->head`), `place_instance_measure_int` (count getter).
Fail at a named row: `place_instance_old_value_returned` (permission), `_free_without_store` (permission),
`_no_shorten` (termination), `_self_cell` (the separation row), `_stale_read`.
Rejected by `check_program`: `placerej_loaded` (`Deref(Deref(..))`), `_member`, `_list_predicate`, `_no_atom`,
`_atom_after`, `_atom_guarded`, `_reads_atom`, `_marked_param`, `_loop_invariant`, `_fold`, `_addr_of_arg`,
`_member_addr_plain_param`.
If two are opened: `place_two_append` (verify, both-empty caller), `place_two_push` (verify), and fail:
`_shared`, `_one_unit`, `_extra_unit` (leak), `_cross_cell`. If refused: `placerej_second_instance`.

## 8. For the lint owner
The instance rows take `p.v_ptr_struct_...` (a cell value), not an identifier: `PRED_ACC_RE`, `PRED_PERM_ROW_RE`,
`PRED_PERM_LE_ROW_RE` admit identifiers (and link reads) only; the snapshot, the separation row and the "atom beside an
instance" rule need their shapes; opening two adds the counted row outside a loop.
