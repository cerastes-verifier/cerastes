<!-- The planning of M4.7 (2026-12-21). A read-only survey: what it takes to accept a predicate instance over `*n`. Tree: cerastes `main` at `6e27aaf7`, the fork at `f60b5cabed`. Nothing was built or run. Kept as the agent wrote it, for the briefings (`.claude/plans/m4-7-function-pointers.md`, section 0). -->

# Survey: accepting `P(*n)` in contracts

I read source, records and tests only; nothing was built or run. I took "inferred" to cover anything not stated by a file, and marked it.

**Main finding.** The example is refused for four independent reasons, not one:
1. **Loaded argument.** The instance is over `*n`.
2. **Atom beside an instance.** `owns(*n) && nodes(*n)` is refused whatever the argument (encode.cpp:10885-10902; check.cpp:3559-3579).
3. **`&node->next` as an argument** of an instance-holding callee (encode.cpp:12852-12857; check.cpp:3445-3459).
4. **No measure.** `nodes_filter` is recursive, so it gets `missing_decreases` (encode.cpp:44896-44927). A user predicate as a measure is M8 (check.cpp:11206-11211), so the port needs a getter measure over `*n`.

## 1. Representation and enforcement

**VIR.** `Expr::Kind::Instance` has `callee` (the predicate) and `a` (the argument): `Formal`/`Result` in a contract, `Local` in fold/unfold (vir.h:653-660). Statements hold it in `Stmt::expr` (vir.h:833-838). `contract_instances` lists top-level `&&` conjuncts without looking at `a` (vir.cpp:2715-2739).

**Encoder**

| Position | Site | Tag, message |
|---|---|---|
| contract | `predicate_use`, encode.cpp:12521, refusal 12597 | `unsupported_annotation`, "over something that is not a pointer parameter or, in an `ensures`, the result (a loaded pointer or an offset: M8)" |
| loop invariant | `loop_instance`, 12618-12633 | `unsupported_annotation` |
| fold/unfold | `fold_statement`, 33293, refusal 33367 | `unsupported_statement` (per pred_rec_reject_instance_forms.c) |
| getter argument | `application`, 14084-14092 | `unsupported_annotation`, "neither a pointer parameter…" |
| getter in measure or invariant old value | 14094-14104 via `requires_hold_instance`, 14240 (`Formal` only) | `unsupported_annotation` |

`contract_instances_of` (14311-14353) silently skips any argument that is not `enk_param_ref`. A loaded instance would be invisible to its callers.

**check.cpp backstops**
- `instance_argument`, 2971-3065. The fallthrough at 3053-3056 is "neither a pointer parameter nor… the result".
- `instance_rules`, 3524. The key is (parameter index or -1); other kinds are refused at 3623-3631 ("record 0071 trap 3").
- Getter arguments: 11040-11066. Measures: 11265-11305. Old value: 3313-3321.
- One loaded form exists already: the list leaf `root->m`, through `list_leaf_root` (vir.cpp:2847), for cerastes-written list predicates only.

**The five pins**
- `pred_loop_reject_instance_loaded.c`: `nodes(n->next)` in a loop **invariant**.
- `pred_get_reject_loaded_read.c`: a getter body reading a global's member. Its header says the older global-read rule fires first.
- `pred_reject_call_address_taken_argument.c`: a call argument `d` whose address is taken (`pd = &d`).
- `own_list_unfold_addr_taken.c`: no inserted `unfold` for an address-taken node variable; `permission` at the read.
- `own_list_store_through_alias.c`: `*pp = m` with `pp = &s->head`; one `lifetime`, two `permission`.

None pins the contract form. The pins that do:
- `pred_rec_reject_instance_forms.c` L43: `stack(s) && nodes(s->head)`. It should stay refused.
- `pred_get_reject_apply_argument_forms.c` L34: `cell_value(*pp)` with `reads(*pp)` and no instance. It flips unless the reader still demands a held instance.
- `pred_reject_atom_beside_instance.c` and `pred_rec_reject_atom_beside_nodes.c`: the atom rule.

## 2. Lowering sites

**General (the argument is lowered as an expression in a state)**
- `instance_node`, lower.cpp:10139: `lower(*e.a…)`. This covers the method contract and `f__wf`; a `Deref` goes through `contract_read` (15041) and is framed by earlier atoms.
- `instance_unit`, 9892: takes any term. It emits `acc(P(a))` and the `lv` permission, guarded by `a != null` if nullable.
- `instance_rows`, 10586: works over `InstRow.ptr`, any term (held, non-null, liveness, pairs). The strict pair row is at 10665-10680. The counted pair of 0074 item 10 is for loops only.
- `instance_in_view`, 34348: lowers both sides, so `G` becomes `n.v == n.v`.
- `apply_node`/`apply_conjuncts`; `old_value_node`, 10223 (sets `cold_`; nested `old` is harmless [inferred]).
- Integer or getter measures: 33700-33712, and `explicit_termination`, 20356. Both use the `CMode::Method` chain, with the caller's side under `old`.

**Keyed by formal, result or local (must change)**
- `instance_arg_value`, 10249: `Formal`, `Result` or list leaf, else null.
- `instance_call_rows`, 10709: `internal_error` unless `Formal` (10746-10756); reads `cenv.formals[k]`.
- `instance_returns`, 10849: fails through `instance_arg_value`.
- `getter_frame_rows`, 10992: `internal_error` at 11007-11012.
- `predicate_leak_rows`, 24069, user branch 24204-24230: `Formal`/`Result` only. The list branch already uses a return-time snapshot (`list_exm_`, 10940-10961). `*n` needs the same, because the row is a `forperm` body.
- Instance measures: 33684 (`Formal`, node predicates only; not needed here).
- Fold/unfold (11068), inserted unfold and loop units (27687): `Local`. They can stay.

**Row order already suits a loaded argument**
- At a call, `call_atoms` (19705) stands before `instance_call_rows` (19708).
- At a return, `atom_returns` stands before `instance_returns` (24534-24537).
- So the cell's permission is asserted before `*n` is read.

## 3. `struct node **n` today

- **Type:** accepted. `owning_field_loads.c` verifies `struct buf **pp`. `pred_get_reject_apply_argument_forms.c`:32 has `struct cell **pp`, where `cell` has a predicate, and only its getter argument is refused. A predicate's own parameter may not be `T **` (encode.cpp:11632).
- **Read and `(*n)->m`:** `owning_field_loads.c` reads and writes `(*pp)->data`.
- **Write `*n = x`:** `owns_block_load_given.c`. The stored value owes a `lifetime`/`WF` row (0040 item 2).
- **`free(*n)`:** `owns_block_load_consume.c`, for `int **`. For the port, unfold takes only a local, so load `*n` first.
- **Cell:** `n.v_ptr_struct_<n>_<tag>`, with flag `d_ptr_struct_…` (lower.cpp:3667-3676).

## 4. `&node->next` and `&s->head`

- **Ordinary callees accept a member address.** `swap_main.c` calls `swap(&p->x, &p->y)`; `heldgroup_lend_member_addr_lit.c` calls `seta(&s->a)`. My greps found no test that lends a **pointer** member to a `T **` parameter, so probe it first.
- **Matching is by `Ref`, not by name.** `call_atoms` (18075) evaluates the callee's place at the argument, `loc(member(node,k),0)`. It then asserts value and flag permission `== write`, flag set, `WF`, and `live_perm(root) > none` (18709-18736).
- **Amount lent:** a fraction, `m/(N+1)`, of the caller's liveness (18985 ff.). `member_lv` (record 0036) makes the member's liveness cell the enclosing block's.
- **After an unfold** the cells are ordinary top-level cells, so nothing special applies [inferred].
- **Refusals that apply:**
  - Reason 3 above. The existing rewrite `link_argument_local` (12779) handles `v->m`, not `&v->m`.
  - For owning nodes, no unfold is inserted for `&v->m` (encode.cpp:33033, a listed limit).
  - A store through an alias of an owning member gets no value row (0071 item 7).
- I found no rule refusing `&p->m` because the structure has a predicate.

## 5. Ties to the entry value

- **The instance has none.** 0069 item 4: "An instance has no ghost amount and no partner." An `ensures` place is read in the return state (0045 item 3), so `nodes(*n)` would mean the new value.
- **`owns(*n)`** is partnered by root and path. The formal `n` is fixed, so writing `*n` changes nothing there.
- **Measure:** 0070 item 12 allows a getter "over an instance of its `requires` with `a` a bare parameter". It must admit `g(*n)`, plus `cerastes_seq_len(g(*n))` (0074 item 9).
- **`cerastes_old_value(g(*n))`** is refused in check.cpp:3313-3321. The port needs it only with an `int` count:
  - The clause `nodes_count(n->next) < INT_MAX` must be re-proved at the fold, so the `ensures` must bound the count by its old value.
  - A sequence getter with no value clause, as in `verifast/reverse.c`, avoids this. I recommend it [inferred].

## 6. Changes and hazards

All sizes are inferred.

| File | Change | Lines |
|---|---|---|
| vir.h, vir.cpp | `loaded_param_root(inst)`: exactly `Deref(Formal)` for a user predicate; comments | 25 |
| encode.cpp | `predicate_use`: admit it when an unguarded `owns(*n)` stands earlier in the same list; new key kind | 40 |
| | `encode_contract` 10885: allow only those `owns(*n)` atoms beside instances | 30 |
| | `contract_instances_of`, `requires_hold_instance`, `application`: `g(*n)`, held instance required | 50 |
| | `instance_call_argument_ok`: `&v->m`, `v` an unmarked variable whose address is not taken | 25 |
| check.cpp | `instance_argument`, `instance_rules` (key and atom rule), `instance_call_rules`, `apply`, `getter_measure_rules`, `old_value_node` | 120 |
| lower.cpp | `instance_arg_value`, `instance_arg_text`, call rows, `getter_frame_rows`, leak snapshot, separation rows | 130 |
| lint_viper.py | `PRED_ACC_RE` and `PRED_PERM_ROW_RE` (5513-5516) admit an identifier or `loc(member(..))` only; the "atom beside an instance" rule (7093), liveness rule, snapshots and `pg_` guards also need it | 150-250, plus tests |

The total is roughly 600-700 lines without tests. The lint is the largest single risk to the estimate.

**Hazards for the auditor**
1. **Liveness unit (highest).**
   - The list holds an amount of `lvloc(block_of(n))` and `write` of `lvloc(block_of(*n))`. If they are one cell, the `requires` is infeasible and the body verifies vacuously.
   - Without a mapped row, a caller fails only at Viper's own exhale, as `internal`.
   - Add a separation row at calls and returns, comparing **`lvloc(...)`**. `separation_rows` compares `block_of` (10699), which differs for a member address even when the liveness cell is shared. It also covers list predicates against block sites only.
2. **`*n` against another instance argument** (`nodes(*n) && nodes(m)`, `*n == m`): the strict pair row must include loaded pointers.
3. **Two parameters with `*n == *m`:** `n != m` comes from `call_atoms`, `*n != *m` from the pair row. Two empty lists are then a false alarm (existing M8 limit).
4. **`*n` written between entry and exit:** twins that store a pointer without its instance, drop the old list (`leak`), or restore the old value after `free`.
5. **Leak exemption:** the snapshot must be taken at the return, after the rows. A stale snapshot would exempt the wrong instance.
6. **Null:** no unguarded `lv` permission. Keep the `perm(P(*n)) <= write` row for a second null unit.
7. **Framing order:** `nodes(*n) && owns(*n)`, or an `ensures` without `owns(*n)`, must be refused or fail in `f__wf`. The chain dummy is `null`, and `P(null)` must never stand in for it.
8. **Key collision:** never key a `Deref` by `index` (check.cpp:3625).
9. **Guarded atoms:** `c || owns(*n)` must not license the instance.
10. **Termination:** a recursion on `n` with `*n` unchanged must fail.

**Spike first, on Silicon**
- Does `live_perm(*n) == write` prove beside the fractional chunk of `n`'s own block, in the callee and after a recursive call?
- Does `assert false` fail after the `requires` and after the `ensures`?

**Limit that remains:** a function holding `owns(*n)` cannot contain a predicate loop (0070 item 11). `byref.c` has no loops, so the port is unaffected.
