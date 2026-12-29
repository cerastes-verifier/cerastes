# A1 in the lowering: table by function (il-analyst-l, phase A, read only)

Base `155d4237e9`, `src/vir/lower.cpp` (lines = today's; find by name after the merge). Evidence: reading, plus `probe/p1.c` -> `probe/p1.vpr` (frozen m3, `silicon_timeout`, no prover run).
Row text by mode: `rows.md` (same directory).

## 0. Result in one paragraph
No new VIR node (`Forall::args[k]` is the read's expression), no new `LStmt` kind, no `lowered.h` or `emit.cpp` edit. `forall_expr` already lowers every trailing argument once, at the site, outside the binder, in the site's mode, with
`fq_ == nullptr`, its obligations going to the site's `Full` before any quantifier row, and substitutes the value for `ForallArg(k)`. So the contract modes (Method, Call, Ret, `f__wf`) and the loop invariant need NO change. The one
edit that changes text is the `check` local; the rest is backstops and one leaf-table note.

## 1. By mode: what happens today's code would do, and the edit
| mode | argument value | framing and the other rows | edit |
|---|---|---|---|
| Method `requires`/`ensures` | `contract_read`: plain read or `(D ? read : dummy)`, post-state sites in an `ensures`; repeated inside `E` | none in the method (they are `f__wf`'s) | none |
| Wf | ghost formal of `GKey{k, path, post}` (element: `elem_key`) | framing row, then arithmetic row, then class rows (creation order in `full.obls`) | none |
| Call / Ret | `contract_read` over the actuals / over the function's own formals in the return state | none; the clause row holds the read | none |
| Inv | `inv_deref` -> `inv_read_at`: `ite` chain over places; its `InvRead` is pushed BEFORE `reads_mark`, so it stays unquantified and `quantify_reads` / `inv_reads_.resize(reads_mark)` do not touch it | framing assert in both runs, flag line, both before the class's | none |
| None (`check`) | `deref` code read: `loc(..).v_int` (or a cell read), with its `Acc`, null/permission/flag obligations | **`fq_check_rows` drops it from the rows' reach** (`reach_parts`) | **bind `t__N`** |

### Two reads of one location (`f__wf`)
The argument's ghost is the scalar read's ghost, nothing more. Same root and member path in one state is ONE ghost (`p1.vpr`: `0 < s->top && (*s).top <= 4` both `hv_0_m0_pre`). Same count in two quantifiers: one ghost. Another spelling
with another key (`s[0].top` beside `s->top`, `n[0]` beside `*n`, `a[1-1]` beside `a[0]`): two ghosts, tied by the cross-root fact `pa == pb ==> g == h` (the loop at `lower.cpp` ~42585: it skips only EQUAL first components, and these differ).
So nothing is lost beyond what a scalar read loses. `_pre` and `_post` stay two; `reads` atoms tie them (fact (d) of the scalar), nothing else does. An argument `a[0]` that is an element of the quantified array gets the tie (b) to `hvq_..(slot)`
(true: one location, one state). Cross-root and keep facts are built from `wf_ghosts_`, so they pick the argument's ghost up with no edit.

### Loop invariant
- The loop carries the place as for any invariant read; a count in no place gives `permission` at the argument's framing assert, and the class rows are then vacuous (`R` = dummy) rather than wrong.
- The argument's flag line is not guarded by its framing (`inv_deref` does not call `frame_flag_line`), exactly as a plain read's today. Leave it.
- Class framing rows hold `R` (heap chain) in `qante`. **Nothing is dropped there**: the reach rule of record 0082 item 4 is `fq_check_rows`' alone (`reach_parts` has one caller). No false alarm in loops from it.
- `push` in a loop: nothing special; both runs re-evaluate `R` in their state. NOT spiked in Silicon (`spikes.md` lists count-from-memory in an invariant and in a `check` as untried): a fixture and a test are needed for both.
- `do ... while (0)` invariants refuse every quantifier already (`check.cpp` 8713).

### `check`
In `forall_expr`'s argument loop, right after `whole` is lowered, for `cmode_ == CMode::None && !a->type.is_ptr() && lreads_heap(whole.e)`:
```
name = new_temp(ltype(a->type));                          // t__<n>: fn_.temps declares it; no user name can be t__<n> (they are v_..)
value = guard ? low::ite(guard, whole.e, inv_dummy(a->type)) : whole.e;
obl(full, nullptr, gdep, low::bool_lit(true), whole.dep, meta("internal", a->loc, "internal check: the value of an argument of a quantifier"));
assign(full.obls.back().stmts, name, value);
whole = LV {low::var(name), whole.dep};                   // before q.args / q.vals are pushed
```
- Order: an obligation with `stmts` is emitted as the statements alone (`emit_full` ~25512: `o.guard` is NOT applied, hence the guard in the value), in creation order for one dependency set. The argument's own rows are created before it; every class row carries `adep`, a superset. The `kq` row already uses this form.
- The test on the LOWERED value (`lreads_heap`) covers a `Deref` and an address-taken local's cell alike; a constant, a local or a parameter gets no local (text unchanged). No existing program has a heap-reading trailing argument (refused today), so V-0.
- `t__N` takes one number of the method's temp counter only in new programs. Two `check`s: two locals. In a loop body: one declaration, assigned each iteration before its use (Viper havocs it at the head; nothing reads it first). Read only by the rows and the fact of its own full expression; a `check` writes nothing.
- `fq_check_rows` itself: no edit (`reach_parts` sees a plain variable and keeps `q < t__N`). Without the local the bound row asks `0 <= q ==> q < len` for every `int` (the reach keeps only the heap-free conjuncts): the false alarm, a good must-verify.
- Well-definedness: the assignment reads the heap after the argument's permission assert, like the third row of a plain `check(s->top > 0)`. **Ask mutator-ts for the negative** `check(forall(.., s->top))` without permission: expected `permission` alone, no `internal` beside it.
- `from_assert` (C `assert`) lowers with `annot_ == false` but the same `cmode_`: if a quantifier is admitted there, the binding applies too.

## 2. Edits by function (`lower.cpp`)
1. New static helpers beside `fq_mentions`:
   - `fq_reads_memory(const Expr&)`: `vir::reads_heap(a)` or a cell read (`Local`, `var->address_taken`). `check.cpp`'s `reads_cell` is a private static: **ask il-analyst-v to declare it in `vir.h`** (else a 12-line copy here).
   - `fq_arg_misused(const Expr* body, int bound_id, int k)`: true where `ForallArg(bound_id, k)` occurs under an `ElemAddr`'s index `b`, or anywhere under `Expr::Kind::Old`.
2. `forall_expr`, argument loop:
   - pointer argument with `fq_reads_memory`: internal error (today a loaded pointer in a `check` is snapshot into a `t__` VARIABLE and `trigger_of` would accept it silently: a real backstop).
   - non-pointer argument with `fq_reads_memory`: internal error where `cf_->pure` (its contract or body), where `fq_arg_misused(e.a, ..)`, or where the argument itself holds `Apply`, `Old`, `OldValue`, `Forall`, `Instance` or `Unfolding`.
   - the `check` binding above.
   - **leaf-table note** (needed, not cosmetic): for each member read in a memory-reading argument (`member_root`, base = the element address's pointer or the root, `fq_elem_struct`), `fq_note_leaf_root(*base, *st)`, as `fq_loop_read` does for `p->m`.
     The lint asks a table on a `requires`/`ensures` line for a binder-free leaf receiver inside a quantifier (`lint_viper.py` `_leaf_uses` ~25157, `clause` = strict; `lint_struct_leaves` ~25255 "has no leaf table"), and `s->top` in the body is one. Without the note every A1 program over a structure fails the lint. Record item 11 (3) already says it (`s->n`).
3. `apply_site_forall`: internal error where a substituted non-pointer argument `fq_reads_memory` (0062 item 7 unchanged: check.cpp refuses it; this is the one place a callee's clause gets arguments from outside).
4. Comments that become false: `fq_resolve` ("an argument reads no memory, so a place over it is a place over the formals": now true of pointers and of indexes only), `forall_expr`'s argument comment.
5. `lowered.h`, `emit.cpp`: none.

## 3. Assumptions "a trailing argument reads no memory", each
| where | assumption | A1 |
|---|---|---|
| `fq_check_rows` + `reach_parts` | a conjunct naming only the binder and arguments is heap-free | **broken**: the local |
| `fq_resolve` | an argument substituted into a binder-free address reads nothing | holds through the index refusal + backstop |
| fact (b), `elem_key`, loop places, `old` whole-chain | an index reads no memory | holds through the same refusal |
| `old` under the binder (`fq_old_`, `contract_read` `outer_old`) | what is under `old` is not evaluated in another state by surprise | **`vals[k]` is lowered in the current state: `old(n)` would silently be the current value**; refused + backstop |
| trigger_of, `fq_ival`, `fq_slot_from`, `fq_block`, `note_member_ground`, `fq_base_formals`, `quantified_callee_offset` | pointer arguments only | untouched; pointer reads stay refused + backstop |
| `apply_site_forall` | app arguments for named parameters read nothing | refused + backstop |
| `expr_touches` / `stmt_touches` | (walks `args`) | a loop or function with `s->top` there counts as touching memory: right, no edit |

No framing disjunct, tie, trigger, interval or `old` is formed over the argument's value anywhere in the lowering: the value is used only by the `ForallArg` case.

## 4. Messages
The lowering writes none for the argument: its rows are the plain read's ("the contract of `f` reads `s->top` without owning it", "this loop invariant reads `s->top` before it is given a value", `check`'s "reads `s->top` without owning it: ..."). `e.c_text` of the read is the clause's spelling. Class rows name only the written pointer argument. No `count_text` / `place_text` change (lower.cpp has no `count_text`).

## 5. Order and size (V-0 after each)
| step | what | changes text | lines |
|---|---|---|---|
| L1 | helpers, the four backstops, comments | nothing (unreachable today) | 60-80 |
| L2 | the `check` local | only programs refused today | 15-20 |
| L3 | the leaf-table note | only programs refused today | 12-18 |
| L4 | after il-analyst-v's and edg-backend's gates: compare Method, Wf, Call, Ret, Inv, check output with mutator-ts's fixtures | none expected | 0 |
Total `lower.cpp` 90-120 lines. L1 to L3 compile and are V-0 before the gates open.

## 6. For the other owners (not mine; I change none)
- il-analyst-v, `check.cpp`: the refusal at ~8800 (`reads_heap || mentions_old || reads_cell`) covers POINTER arguments too and must stay for them; `in_count_`/`str_count_root` apply the count's rules to a contract's trailing argument (~8791-8799): check they do not still refuse the read. Item 8 says "an ordinary function": a function-pointer type's contract (and a `pure` one) should keep refusing, as item 7's "ordinary" does; the lowering would handle it, so this is a gate only.
- edg-backend, `encode.cpp`: `++cx_.no_read` for a quantifier's trailing argument (~35119) and the message lists.
- lint-owner: a `check`'s run of rows now holds `t__N := <read>` (guarded: `G ? <read> : 0`) between the argument's asserts and the class rows; A1's reads inside `E` are binder-free receivers: `loc(member(X,k),0)` (also nested), `loc(block_of(X), offset_of(X)+c)`, `loc(member(X,k), c)`, a global's, `loc(..)` of a loaded pointer, each possibly inside `?:` chains, in loops the place chain with `kv > none` tests; "any other receiver is refused" (record 11 (2)) must admit these.
- mutator-ts / mutator-tests: must-verify and must-fail per mode (rows.md "Faults"); the loop with a body that writes the count (`push`); the unframed count in a `check` (above).

## Not checked
Nothing was run through Silicon. No lint run on any A1 text. The merged base (S15, M5b, C++ library) was not read: `full_exprs`, `emit_full`, `forall_expr`, `fq_check_rows` must be re-found after it.
