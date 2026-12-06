# M4.5f2 planning survey: how loops are encoded today, and what blocks the popn and dispose loops (2026-12-06)

A read-only survey by an Explore agent (Sonnet) of the planning session of M4.5f2, saved verbatim (the agent's final
report). Claims tagged [read] were read by the agent at the cited lines; [inferred] ones were not run. Nothing was built or
run. **Where this report and the plan (`.claude/plans/m4-5f2-recursive-predicates.md`) differ, the plan is later.**
Known differences: the plan's item 11 takes "Decisions for the plan" 1 and 2 as a rule (an invariant instance's
variable is a holder; every other carrier of heap memory is refused in a predicate loop) and decision 3 as its leak
rows; the brief's examples are superseded by `port.md`.

---

# M4.5f2 survey: how loops are encoded today, and what blocks the popn and dispose ports

## Corrections to the brief

- **No generated `.vpr` exists.** `find build -name '*.vpr'` returns nothing, and `/tmp` has only unrelated lint mutants. Section 1 quotes `tests/viper-smoke/memory/s37_c_adv_two_holders.vpr` instead. Its header says "Emitted by the lowering … (`--keep-vpr`), reduced by hand", so it is real lowering output for a loop with a heap place. [read]
- **A measure may already read memory.** Loop measures (0038 item 6) and function `decreases` (0039 item 8) can read `*p`. What is refused today is a call, an application, an instance or `cerastes_old_value`. [read: `check.cpp:3892-3919`, `0039:205-218`]
- **Loop `decreases` is not an explicit assert row.** It is Silicon's termination plugin: `decreases <e>` on the Viper `while`, and `decreases` on the method. Cerastes adds its own explicit assert only when another call precedes the recursive call in one expression (0021 item 4). [read]
- **A plain `cerastes_old(x)` in a loop invariant is refused today.** What exists is `cerastes_old(a[k])` under a quantifier, inside the `pure` function that a loop invariant's `cerastes_forall` names. [read: `encode.cpp:21715-21730`]
- **The back-edge predicate leak row is a hazard for `stack_popn`.** Its body calls `stack_pop`, whose `ensures` holds an instance, so `loop_may_allocate` is true. The row `forperm x [stack(x)] :: false` would then stand even though the invariant carries the instance (section 6). [read + inferred]
- **Your examples need predicate features that M4.5f1 still rejects.** These are a block atom on a structure with a pointer member, a nested or recursive instance, and an atom beside an instance (0069 "Not built", M4.5f2). Sections below treat those as given.

## 1. How a loop is encoded today

**Emitted Viper** (`s37_c_adv_two_holders.vpr:100-140`; names such as `hb_`, `kl_`, `kt_`, `kv_`, `kd_`, `ds_` and `vs_` are the loop's entry ghosts):

```
hb_v_t__0__0 := v_t__0                       // entry snapshot of the loop-assigned pointer
if (lvloc(block_of(hb_v_t__0__0)) == lvloc(block_of(v_s__1))) { }   // case splits against every other place
kl_h0__0 := perm(lvloc(block_of(hb_v_t__0__0)).lv)                  // liveness snapshot
kt_h0__0 := perm(loc(block_of(hb_v_t__0__0), (-1)).tok)             // free-token snapshot
kv_h0__0 := perm(hb_v_t__0__0.v_int)  ... kd_/ds_/vs_ ...          // value, flag, value snapshots
while (((v_i__6 < v_n__4) ? 1 : 0) != 0)
  invariant (hb_v_t__0__0 != null) ==> (acc(hb.v_int, kv) && acc(hb.d_int, kd))
  invariant (hb != null) ==> acc(lvloc(block_of(hb)).lv, kl)
  invariant (hb != null) ==> acc(loc(block_of(hb), (-1)).tok, kt)
  invariant ((hb != null) && (kv > none)) ==> (hb.v_int == vs)   // plus range and flag lines
  invariant <user clause> ... invariant <obligation clauses>
  decreases v_n__4 - v_i__6
{
  if (v_t__0 == hb_v_t__0__0) { }            // case split first in the body
  ...body...
  assert (hb != null) ==> (!((perm(hb.v_int) < kv) || (perm(hb.d_int) < kd)))   // back-edge rows
  assert (hb != null) ==> (!(perm(lvloc(block_of(hb)).lv) < kl))
  assert (hb != null) ==> (!(perm(loc(block_of(hb), (-1)).tok) < kt))
}
if (v_t__0 == hb_v_t__0__0) { }              // case split after the loop
```

- **After the loop:** the function continues, and the function-end `assert forperm t: Ref [t.tok] :: false` closes the method.
- **Order of what `loop()` writes:** [read: `lower.cpp:24352-26350`]
  - The automatic range invariants of assigned outer locals, then the places' permission and value conjuncts (`internal` rows).
  - Then the user invariants, each preceded by its own obligation clauses (`25930-25972`).
  - Then the measure's obligation clauses and the `decreases` line (`25975-26013`).
  - The framings are asserted at entry right after the snapshots (`26080-26085`). The back-edge rows follow the body (`26160-26290`).

**Loop "places":**
- **What they are.** Everything the loop carries; "The loop takes everything the function holds of each place; the frame keeps nothing of it" (0038 item 3, `0038:73-120`). [read]
- **How they are computed.** `loop_places` (`lower.cpp:22684`) builds them from: [read]
  - `held_keys` (`22626`): parameters with a `requires` atom, plus a derived key through a load, plus the `owns_block` sites of the contract. **An instance is not an atom and is not seen here.**
  - Cells of every open scope.
  - Heap places (`23099-23230`): every pointer local that is used in the loop and is not declared in it, not address-taken, with a non-`void` pointee.
    - Its base `hb` is the entry snapshot if the loop assigns it.
    - A pointer local the loop does not use becomes a "holder" (`23125-23140`): only case splits, no conjuncts.
    - A used local copy of a parameter that has no atom, such as `s` in your `stack_popn`, also becomes a heap place (`23168-23172`). [inferred from the code read]
- **`writes_in` and `stmt_touches`:**
  - `writes_in` (`22366`) fills `LoopWrites` (`22009`: written field suffixes, cells by name, globals, struct-global leaves). It decides each place's `reach`, meaning whether its value invariant is full or only for partial amounts.
  - `stmt_touches` (`21588`) decides `frame` (`24824`). `Fold` and `Unfold` return true (`21601`); `Instance`, `Unfolding`, `OldValue` and `Apply` are touching expressions (`21549-21556`).
  - Written-atom machinery (`bsites`, `owners`, `wats`, `wbs`) is a separate, larger system for `owns`-style invariants, not relevant to instances today.

**Where liveness is "snapshotted":**
- `kl := perm(lvloc(block_of(hb)).lv)` at entry. The invariant demands `acc(lv, kl)`, and a back-edge row asserts `perm >= kl` and ends the path on failure (`26186-26200`, `emit_ending_assert` at `18083`).
- 0038 item 3 and 0047 item 10 designed this; `Place::live` and `Place::heap` are at `2640-2700`.
- The pinned false alarm `tests/memory/negative/heap_array_loop_struct_member_ptr_unit.c` is 0065 item 19, a different mechanism (a lost place for a pointer into a heap struct member). 0069 item 6 borrows its name for "heap places snapshot liveness for pointer locals".

**What "the loop's places would have to learn the cells an `unfold` gives" means in code:** [read, then inferred]
1. **`writes_in` (`22449-22456`).** It has no `Fold`/`Unfold` case that records anything: it calls `internal_error`. It is reached from `loop()` (`24380`) on the loop body, and from `need_lb` (`22496`) on the whole function body whenever a loop has a place through a load. The `check.cpp` rule exists so this is never reached.
2. **`LoopWrites` and `loop_places`.** Neither records which cells an unfold or fold gives or takes, nor does any place type model "permission arrives or leaves inside the iteration".
3. **`loop_places` snapshots.** It takes the amounts at loop entry only. An `unfold nodes(n)` inside the body makes `n`'s cells appear, and the body's `free(n)` consumes its liveness cell and token. The back-edge row `perm(lv) >= kl` for the entry snapshot would then fail. This is the likely false alarm for `stack_dispose`. [inferred]
4. **The fold and unfold statements themselves** (`fold_stmt`, `9802-9830`) are lowered fine. They emit the `perm(P(a)) >= write` row, then the fold rows, then Viper `fold` or `unfold`.

**Is memory the loop does not touch framed automatically?** Yes, in two layers:
- **A loop whose `stmt_touches` is false and which has no return or outward goto:** `places.clear()` and `arrays.clear()` (`24844-24847`). Silicon's frame keeps everything the function holds. `pred_loop_beside_instance.c` is this case: the instance and its liveness cell are framed, and the record says it verifies (0069 as built, item 6).
- **A loop that touches memory:** whatever is not a place is also outside the invariant, so Silicon frames it. Silicon merges the frame at the loop's out-edge (0038:79, S28 P1). [read for the claim; inferred for this program]
- **For `stack_dispose`:**
  - After the first `unfold`, the cells of `*s` are in no `requires` atom and `s` is not used in the loop. `s` is therefore a holder with no conjuncts, and its cells stay in the frame. `free(s)` after the loop should find them.
  - `n` is used and assigned, so it is a heap place. The body would hit the entry-snapshot problem above. [inferred]
- **A body that uses an instance held outside the loop** (listed limit, 0069 as built) fails at its held row: the loop body sees only the invariant, so `perm(P(a)) >= write` at the call fails (`instance_rows` at about `lower.cpp:9588`). There is no refusal; it is a real row error.

## 2. The refusals to lift

| Construct | Encoder (tag, text) | `check.cpp` backstop |
|---|---|---|
| fold or unfold in a function with a loop | `encode.cpp:30058-30062` `unsupported_statement`: "…in a function that holds a loop (the loop's places would have to learn the cells an `unfold` gives: M4.5f2…)". Bookkeeping at `298-302` and `29600-29610` (`has_loop`, `first_fold`) | `fold_loop_rule` at `check.cpp:1593-1630`, called at `1966`: "a `fold` or an `unfold` in the function 'f', which holds a loop (record 0069 item 6: M4.5f2)" |
| instance in a loop invariant | `predicate_use` at `encode.cpp:8544` calls `reject_call_in_annotation(..., true)`. Tag `call_in_annotation`; message home added at `8418-8421`: "an instance of the predicate in a loop invariant: M4.5f2, decision 0069 item 4". Message text at `diagnostics.def:141`. Pin: `negative/pred_reject_instance_in_invariant.c` | `instance_node` at `check.cpp:1385-1401`: instance outside `instance_ok_` positions ("…a loop invariant…: M4.5f2"). Lowering `internal_error` at `lower.cpp:9537-9546` |
| getter (`pg_`) in a loop invariant | `encode.cpp:9425-9426` `unsupported_annotation`: "a call of the getter … in a `check` or a loop invariant (M4.5f2) (decision 0069 item 8)" (applied after `applies no function` at `9384` for `decreases`) | `apply` at `check.cpp:7089-7094` (`getter && !in_pure`). Lowering `internal_error` at `lower.cpp:30960-30968` |
| `cerastes_old_value` in a loop invariant | `old_value_form` at `encode.cpp:10266` `unsupported_annotation`: "in a `check`, a loop invariant or a `decreases` (M4.5f2)" | `old_value_node` at `check.cpp:1509-1514`: `ctx != Ctx::Ensures` ("outside the `ensures`…"). Lowering `internal_error` at `lower.cpp:9584-9591` |
| application (`pf_` or `pg_`) in a function's or loop's `decreases` | `application` at `encode.cpp:9384-9386` `unsupported_annotation`: "in a `decreases` (a measure applies no function: M4.5f2) (decision 0062 item 4)". Predicate in `decreases`: `call_in_annotation` with home text (`8422-8425`) | `apply` at `check.cpp:7054-7062`: "outside a `check`, a loop invariant, a `requires` and an `ensures`… (a measure… never)", reached from `measure` (`3896`) at `1962` (function) and `4218` (loop). Pins: `tests/scalar/negative/reject_pure_call_in_{function,loop}_decreases.c` |
| instance in a `decreases` | via `predicate_use` at `8544` | `instance_node` at `check.cpp:1400` ("…a measure…") |
| `cerastes_old` (plain) in a loop invariant | `encode.cpp:21726-21730`: `old_outside_ensures` | not applicable |
| `cerastes_old_value` in a function's `decreases` | `encode.cpp:10266` has `loop_clause` and `check_clause`; a function `decreases` falls through to "outside an `ensures`" (`10275`). The same refusal covers it. | `check.cpp:1513` |

0062 item 1's table row ("a call in a function's or a loop's `decreases`") is the record text for the `decreases` row (`0062:123`).

## 3. `pf_` applications in a loop invariant today (0062 item 7)

- **Dispatch:** `apply_node` (`lower.cpp:30950`) calls `apply_inv` (`31092-31238`) when `cmode_ == CMode::Inv`. `apply_check` is the `check` variant. [read]
- **Framing rows, emitted before the user's clause (at entry and at the back edge):**
  - `apply_inv` pushes one `InvRead` per callee atom, holding the argument pointer, the interval, `r.app = &g`, and `r.text = site_call_text(...)` (`31115-31147`). Each becomes a `Framing` (`25952-25954`).
  - The framing is asserted at entry (`26080-26085`) and at the back edge (`26340-26350` and the following loop).
  - The meaning: the callee atom's interval lies inside one place the loop holds (a range or array place, no quantifier). The row is `permission`: "this loop invariant calls `g`, which reads `a[0..i)`, which this loop does not hold" (`inv_framing_meta`).
  - Then obligation-clause invariant lines, in this order (`31160-31232`): per-atom pure lines (`precondition`), the named-array bound (`out-of-bounds`), the flags over the interval (`uninitialized`), the value clauses, then the callee's quantified clauses.
  - The value is `(G ? pf(args) : d)` (`31232`).
- **What would differ for a getter whose frame is an instance held by the same invariant:**
  - The frame is `perm(P(a)) > none` from the user's own instance conjunct. It is not a loop place, so `inv_framing_any`/`InvRead` has no shape for it (`apply_inv` iterates `atoms_of(g).sites`, which has no instances).
  - A new row kind is needed: "instance held by an earlier conjunct of this invariant". It must be asserted at entry and at the back edge, in evaluation order against `prior`.
  - The guard `G` must test the instance's presence, as in `apply_node`'s method mode (0069 item 8: the instances "in view").
  - `apply_node` currently `internal_error`s for a getter in `Inv` (`30958-30968`), so a new `Inv` branch is needed.
  - The back-edge row asserts the current heap; the instance must be held there as well.
- **Lint:** `lint_pg_applications` forbids `pg_` in an `invariant` (`lint_viper.py:5441-5476`; "never an invariant", `5476`). Pure `pf_` applications are allowed there.

## 4. `cerastes_old` in a loop invariant today

- **Shape accepted:** `cerastes_old(P[K])` inside the `pure` function that a loop invariant's `cerastes_forall` names. `P` is a pointer parameter of that function, `K` is its bound variable, and the argument bound to `P` is a pointer parameter the verified function never assigns and has a `requires` range atom for (record 0065 item 14). [read: `0065:764-835`]
- **Encoder:** `old_element_in_quantifier` (`encode.cpp:16924-17006`), reached from `indirect_read` at `21715-21730`. It builds `Old(Deref(ElemAddr(ForallArg, Bound)))`.
- **VIR check:** `old` under a binder in an invariant, with the assigned-or-address-taken parameter test (`0065:801-805`).
- **Lowering:**
  - `old_in_invariant` (`lower.cpp:12821`) sets `fq_old_` and lowers the read.
  - `fq_loop_read` routes it to `inv_entry_read` (`12896-12930`).
  - `inv_entry_read` wraps the value in `low::old_(v)` and the flag in `low::old_(f)`, Viper's **unlabeled** `old(...)`, which is the method's entry state.
  - Its framing is over the entry places only (the function's `requires` range atoms over its formals). It emits a `permission` obligation: "this loop invariant reads the entry value of `a[k]`, which no range of the function's `requires` owns".
  - `low::old_` is at `lowered.cpp:131` (unlabeled) and `138` (labelled `old[L]`). The labelled form is used for loop "kept" rows, with a `label(out, array_label)` before the loop (`25936-25940`). [inferred for the label site]
- **Tests:** `tests/memory/inc_all_second_invariant.c`, `old_loop_entry_formal_count.c`, `old_loop_entry_reads_range.c`.
- **For `cerastes_old_value` in a loop invariant:** `old_value_node` (`lower.cpp:9584-9601`) already emits `low::old_(lower(*e.a))` with `cold_` set. The only gates are the `Method`, `Ret` and `Wf` check at `9586`, plus `check.cpp:1513` and `encode.cpp:10266`. The mechanism needs no new Viper construct, but entry `old(pg(args))` of a loop-local pointer would be wrong. The argument must be a never-assigned parameter, as for 0065 item 14.

## 5. Measures (0013, 0062 item 10, 0038 item 6, 0039 item 8)

- **Loop measure:**
  - Lowered in `Inv` mode (`lower.cpp:25975-26000`) as `w.decreases.push_back(mv.e)`, one `decreases` line on the Viper `while`.
  - Its own obligations are invariant clauses, and its heap-read framing goes to `framings`.
  - Failure is `termination.failed` (category `termination`) at the measure (`26005-26012`).
  - The entry value is captured by Silicon's plugin. Cerastes has no ghost for it. Viper compares across consecutive iterations (0013 item 2).
- **Function measure:**
  - Emitted as `m.decreases_` on the method (`lower.cpp:30054-30082`). A heap-reading measure is lowered with `set_ctx(f, CMode::Method…)` and chain guards over the `requires` atoms.
  - "A measure that reads memory is written plainly" (no `old`): Silicon evaluates the caller's measure in its entry heap and the callee's in the current heap (0039 item 8, 0038 item 8, S28 P6).
  - `f__wf` is the only well-formedness check of the measure (Silicon never checks it).
  - A `pure` function's measure is `lf.decreases_` (`31487-31506`).
- **Recursive call site** (`lower.cpp:17167-17195`):
  - Every call to a callee that has a measure gets `item.has_termination`, so Silicon checks the call.
  - `explicit_termination` (`17619-17662`) is added only if `in_cycle(fn_.f, &callee)`. It is printed only if another fixed point precedes the call in the expression (0021 item 4).
  - It reads the callee's measure over the arguments in the current heap (`set_ctx(callee, Method)` at `17630`) and the caller's measure under `old` (`cold_`, `17644-17648`). The comparison is `lex_decreases`.
- **For your `nodes_get_sum`:**
  - The existing shape is right. The callee's measure is read in the call's state, with the callee's atoms framing it, and the caller's measure is read in the entry state. This is exactly the heap-reading-measure design (0039 item 8).
  - **Missing:** the measure's framing is built from `requires` atoms (`site_guard`, `AtomSite`). An instance is not an atom, so the framing for `nodes_count(n)` in `f__wf` and in the callee-at-call path has no chain.
  - A getter in a measure would need a framing row `perm(P(a)) > none` at three places: `f__wf` under the `requires` instance, at the callee-at-call read (where `nodes(next)` must be held), and for the caller's measure under `old`.
  - Lowering `old(...)` of a getter in the explicit check relies on the `cold_` mode. For the instance form it is `old_value_node`, not `Old`. [inferred]
  - `check.cpp:1958-1963` also gates the measure: `apply_ok_` is false there.
- **What stops a measure reading memory or calling a function:** reading memory is permitted. Calling is refused at `encode.cpp:9384` (applications) and `8422-8425` (predicates, `call_in_annotation`). The backstop is `check.cpp:7054-7062`; the `pure`-function side has `check.cpp:5564` (`new_form_rules`).
- **Lint:** a `pf_`/`pg_` application stands in no `decreases` (`12655`, `5468`).

## 6. Leak rows at the back edge

- **Token leak row** (`lower.cpp:26312-26325`): emitted when `heap_ && (loop_may_allocate(s) || !wbs.empty())`. It is `forperm t [t.tok] :: <loop_token_exemption(...)>`, category `leak`. The exemption is the tokens the invariant carries (owners, written sites, heap-place tokens), built by `loop_token_exemption` (`27633+`).
- **Predicate leak row** (`26327-26332`): emitted when `heap_ && loop_may_allocate(s)`, through `predicate_leak_rows(*fn_.f, end, w.then_body, nullptr)`.
  - `predicate_leak_rows` (`21132-21170`) loops over every read predicate in the program. The exemption is `false` when `env == nullptr` (the back edge); at a function end it is the disjunction of `x == a` over the `ensures` instances (`21147-21167`).
  - Message at the back edge: "an iteration of this loop may end while it still holds a `P`, which owns an allocation that the loop does not carry to the next iteration".
- **`loop_may_allocate`** (`27593-27613`): scans `calls_in_stmt` and returns true if any callee's `contract_instances` has an `in_ensures` site (0069 item 7) or its `blocks_of` has an `in_ensures` block site. [read]
  - It looks only at callees. A body that itself `fold`s, or an invariant that carries an instance with no allocating callee, does not trigger the row. After lifting the fold refusal, a fold in the body would need `loop_may_allocate` to know `Fold` too. [inferred]
- **What the exemption needs:**
  - The back-edge exemption becomes `x == a` over the instances the invariant carries, guarded as they are guarded (`prior` and the carrier guard), instead of the constant `false`.
  - The invariant's instance pointers must be known at `predicate_leak_rows`. They could be named formals, locals, or entry ghosts, whichever the instance's argument is.
  - **Lint (`scripts/lint_viper.py:5208-5222`) refuses this today:**
    - `names(d)[0]` is the method's formals and results only, so a local such as `n` is refused.
    - The exemption must be exactly `x == a` over the `ensures` instances of that method, so any other exemption is refused. For `stack_popn` the `ensures stack(s)` coincides with the invariant's instance; for `stack_dispose` there is no back-edge row at all.
  - The same applies to the function-end row (`21127`): after the loop in `stack_dispose`, nothing of `nodes` remains, so `false` is right.

## 7. Lint (`scripts/lint_viper.py`)

Default deny: every line that names `P_<name>__<id>` and is not classified is an error ("a predicate name outside the shapes the encoder writes…", `5224`).

- `lint_predicates` (`5044-5230`):
  - Classified shapes are `requires`/`ensures` clauses of a method with a body (`PRED_CLAUSE_RE`, `5103-5158`), `assert perm(P(a)) >= write` (`5161-5167`), `assert perm(P(a)) > none` (`5168-5180`), `fold`/`unfold acc(P(a), write)` (`5182-5191`), and the leak row (`5193-5200`).
  - **An `invariant` line holding `acc(P_...)` is classified by none of these.** `PRED_CLAUSE_RE` is `requires|ensures` only, so it is refused by the default-deny rule.
  - `fold`/`unfold` are allowed in any method with a body that is not a `__wf`, with no restriction on loop bodies. The lint is therefore not what blocks them inside a loop (the `check.cpp` rule is). The map entry must be `fold.failed`/`unfold.failed` with category `internal` (`5189-5190`).
  - A line that names a predicate and has a `let`, `forall` or `exists` is refused (`5113-5115`).
  - Leak-row exemptions: see section 6.
- `lint_getters` (`5253-5440`): a `pg_` function is bodied, with an empty `decreases` and no `ensures` (`5281-5283`), and has a `__wf` method.
- `lint_pg_applications` (`5441-5560`):
  - Stands only in a method's `requires`, `ensures` or `assert`, never an `invariant`, `decreases`, `__wf`, function, or prelude function (`5463-5476`).
  - Always guarded as `(G ? pg(args) : d)`.
  - Under `old` it is exactly `old(G ? pg(args) : d)` (`5506-5520`).
  - Framing `assert perm(P(a)) > none` stands before a call or return; `f__wf` holds `prior ==> G`.
- `HEAP_READ_RE` (`7927`): an application of `pf_`/`pg_` counts as a read of memory, so positions that must read none refuse it.
- `ROW_KINDS["invariant"]` (`6822`) is `{acc, kept_flag, range, kept_value}`, so any other loop-invariant row class is refused.
- **`old(`:** a labelled `old[L]` in an `invariant` is a kept row only (`7131-7134`). Unlabeled `old(...)` in an invariant is not named by a rule I found. That is a gap in my read, not a confirmed permission. [inferred]

The M4.5f2 lint work, in outline:
- Admit an instance conjunct in an `invariant` with its `!= null` and liveness lines beside it.
- Admit `pg_` in an `invariant` and `decreases`.
- Widen the leak-row exemption to the loop's carried instances over locals and ghosts.
- Decide whether `old(pg ...)` may stand in an `invariant`.

## Decisions for the plan

1. **Place and invariant clash.** A user-written instance clause in an invariant holds `acc(P(a), write)` and `acc(lvloc(...).lv, write)` (item 4's shape). A heap place for the same pointer, such as `s` in `stack_popn`, also carries `acc(lvloc(block_of(s)).lv, kl)`. Two demands on one liveness cell is the double-count class of 0065 item 14's S52. The plan must pick one carrier. [inferred]
2. **Entry snapshots.** Heap places snapshot at entry (`kl`, `kt`, `kv`) and assert `perm >= snapshot` at the back edge. For `n` in `stack_dispose`, the body frees the entry object, so the back-edge row for the entry snapshot cannot hold. An instance-carried pointer needs a different treatment (for example, no heap place for a pointer whose block is carried by an instance). [inferred]
3. **Two leak rows.** The predicate leak row and the token leak row both need to know the carried instances. The `loop_may_allocate` trigger needs a "body folds" case once folds are allowed in loops.
