# S12 lowering survey (main, 849b4b64)

`L` = /home/matt/Documents/cerastes/cerastes/src/vir/lower.cpp. `LV` = /home/matt/Documents/cerastes/cerastes/scripts/lint_viper.py. `[read]` = I read the lines. `[inferred]` = my conclusion.

**Verdict: feasible.** No emitting function on the return path reads loop-dependent state, so the moved rows would be textually identical. Two caveats:
- The rows must be **generated at `ret()` time** into a side buffer, because they depend on open scopes.
- The exact block layout proposed (`goto l_end` before the landings, `goto l_end` after each) breaks `lint_viper.py` in four or more places (see Q7).

## 1. What `ret()` emits after the value

`ret()` is L:22743-22815 [read]. In order:

| Step | Function | Emits | Loop state read? |
|---|---|---|---|
| a | `scope_end` L:6009-6029, per scope, innermost first | Owners first if the scope has a struct leaf or an address-taken owner, else cells first | None. Reads `fn_.scopes[k]` [read] |
| b | `scope_exit` L:6327 on (read to about 6425), `array_scope_exit` L:6199-6326 | `lifetime` asserts, marked range rows, `exhale`s, and `t__N := <first slot>` per array member of a struct (L:6357) | None [read] |
| c | `owners_exit` L:5770-5847, via `ending_row` L:4666-4683 | `if (!(held ==> owners)) { assert false }` | None directly. Reads `fn_.scopes` 0..k, `fn_.gowners`, `returned_owners` (L:5732) [read] |
| d | `noreturn` row L:22772-22778 | `assert false`; `postconditions` is skipped | None [read] |
| e | wf rows L:22779-22808 | `permission` rows over `res` or its leaves | None. Uses only `s.expr`'s spelling [read] |
| f | `literal_returns` L:25012-25051 | Held groups, read-only globals then literals. Nothing in the entry function | None [read] |
| g | `atom_returns` L:23295 to about 24290 | Pass 0, `out_N := ...` (L:23520 area), separation rows, atom rows, array parts (`t__N` at L:23781), range rows | None found. I did not read L:23800-24080 |
| h | `block_returns` L:24885-25007 | `block_rows` per site, `t__N` through the `adda` sink (L:24941), pair rows | None [read] |
| i | `instance_returns` L:10857-10971 | Separation rows, **fold on demand**, held rows, `exm_L<n>__0 := ...` | None [read] |
| j | `postconditions` tail L:25061-25170 | `internal` wf rows, then per clause `getter_frame_rows` (L:11000) and the clause row(s) | None [read] |

**The loop-state check.** I grepped every use of the loop-state members in L. None is on the return path:
- `cur_loop_`: only `lb_name` (L:11610), called at L:26263, 26296 and 28945.
- `loop_stack_`: L:10730, 10743-10747 and 10846 (call rows), and L:26321 (loop places).
- `active_w_`, `active_lbs_`: L:19262 (call), 23042 and 23080 (`result_splits`, after a call).
- `framed_ghosts_`: L:4535, 4574, 4619 (`held_updates`, after a call or free).
- `hs_ghost_`: L:4911 (`leaf_hs`) and L:31862, both loop rows.
- `heap_entry_`, `heap_holders_`, `heap_arrs_`, `loop_owner_ids_`, `loop_owner_list_`, `wsite_*`: loop lowering only.

**The nearest miss** is the fold on demand. The call version passes `second_of_its_predicate || (over_leaf && !loop_stack_.empty())` (L:10846). The return version passes only `second_of_its_predicate(is, k)` (L:10925), so its text is loop-independent [read].

**State that does matter, though not loop state:**
- **`fn_.scopes`**: the rows for scopes opened inside the loop exist only while `ret()` runs; they are popped at L:22327 and 22739 [read]. Generating rows at the end of the method would silently lose them.
- **Contract mode**: `atom_returns` and `block_returns` set Ret mode under `CtxSave` (L:23313, 24896). The clause loop uses `set_ctx` (L:25086). `getter_frame_rows` runs after that `CtxSave` has closed, so in the ambient mode, None at a statement [read].
- **`annot_`, `ghost_stmt_`**: set for a whole lemma body (L:34449). A lemma cannot contain a loop (`lemma_stmt_kind_ok`, check.cpp:6197 on) [read].
- **Counters** (`fn_.ntemp`, `list_exm_` size, `assert_count_`): order-dependent. Generating at `ret()` time keeps `t__N` and `exm_L` names as today [inferred].

`exm_<n>` (no `L`) is written only by `leak_row`, through `leak_exemption` (L:24341, resets `exm_count_`) and `exempt_owned_fields` (L:24304), not by a return [read].

## 2. Loop nesting at `ret()`

- **The test to use:** `loop_stack_` (L:37417), pushed at L:28234 and popped at L:28249 and 30480. `loop_stack_` is non-empty exactly when `ret()` is writing inside a Viper `while` [inferred from the single push site].
- **Not usable:** `fn_.jump_depth` and `fn_.label_depth` (L:2702-2703) are scope depths by jump id. `fn_.nloop` is a running count. `cur_loop_` is 0 both outside loops and in loop 0.
- **`do { } while (0)`:** `loop()` sends it to `do_once` (L:28211-28215) before the push. It emits no `while`, so a return there is correctly "outside" unless an enclosing real loop exists [read].
- **Loop lowering:** `loop()` is L:28207-30481. The body is lowered once (L:30220), the step once (L:30227).
- **All `stmt()` call sites:** L:22244, 22248, 22322, 22728, 30220, 30227, 33267, 34451 [grep]. Each writes straight into the final tree. There is no dry run, clone or discarded buffer, so `ret()` runs once per `Return` [inferred].
- A `for` step cannot hold a return (`step_shape`, check.cpp:9118 on) [read].
- The only `LStmt::Kind::While` is L:28218. The `fake.kind = While` at L:31139 and 31296 are synthetic VIR statements used to collect atoms, never lowered as statements [read for 31139].
- An `if`, a `switch` (gotos and labels, L:22662 on) and a block create no separate Silicon frame [inferred].

## 3. Sites that special-case a return or outward goto in a loop

| Site | Today | After the move |
|---|---|---|
| `struct_local_framed_in` L:5338-5360 | A return or outward goto forces an unnamed owning struct local to be carried | Correct. The return half becomes redundant; the goto half is still needed |
| `loop_carries_groups` L:13632-13652 | A return or outward goto makes the loop carry held groups | Correct, return half redundant |
| `loop()` `frame` L:28700-28718 | Same, for all places, in a loop that touches no memory | Correct, return half redundant |
| `equated_in_then` L:14099-14111 | Uses only `labels`; ignores `has_return` | Unaffected |
| `calls_run_last` / `nothing_runs` L:13888-13975 | A `Return` ends a path, so a call before a return in a loop qualifies for the older lend text (used at L:19303) | Still true: only the return's rows follow |

Removing a redundant half changes the Viper of loops that contain a return and drops carried facts. It is optional [inferred].

**Predicate loops** (`is_predicate_loop`, vir.cpp:3174-3188) [read]:
- A loop is one if an invariant holds an instance, or `stmt_holds_fold` (vir.cpp:3126) is true of the body or step.
- `stmt_holds_fold` is syntactic: a written or inserted `Fold`/`Unfold`, a call of a list holder in `s->expr` or `s->addr`, a lemma call holding an instance, or a nested loop with a list instance.
- The return's own fold on demand is not a VIR statement, so it never counts. That is record 0071 item 14's rule.
- **`return f(x);` with `f` a list holder does count**, because the check reads `s->expr` of any statement. The move does not change this.

**Refusals:**
- I found no diagnostic in check.cpp or encode.cpp that refuses a program because of a return in a loop [grep over both]. The 0032 refusal survives only as decision text (0032:165).
- `predicate_loop_rules` (check.cpp:11316) and `predicate_loop_ok` (encode.cpp:34979) never mention returns. They refuse, in a predicate loop, any cell local, owner, `requires` permission atom, literal or read-only group, or globals in the entry function [read].
- So at a return in a predicate loop, `scope_exit` and `owners_exit` emit nothing. The rows that can fail are the `ensures` block, instance and clause rows [inferred].

## 4. State the moved rows write

Viper locals assigned by the moved rows:
- `t__N` temporaries, each fresh and read only by the rows that follow (L:6357, 23781, 24941).
- `out_N`, method results (in `atom_returns`).
- `exm_L<n>__0` (L:10965-10970), read by the list-predicate leak row after `l_end` (L:24471).

The rows also `exhale` cells and `fold` predicates.

- **`owners_exit` does not assign `held_`.** It only reads it [read].
- `res` and its leaves are assigned in place (L:22759, 22766), so they stay loop targets as today.
- Moving the rows removes `t__N`, `out_N` and `exm_L*` from the loop's assigned set. Each is reassigned on every path before being read, so losing the havoc is harmless [inferred].
- All Viper locals print at method top (`m.locals`, emit.cpp `method()`), so names of loop-body locals are in scope in a landing block [read].

## 5. Epilogue and later passes

- **Epilogue:** L:34455-34481 [read]. Landings belong between L:34475 and L:34476, after all three fall-through forms.
- **Buffer home:** `Fn` (L:2664) fits, because it is per-function state and `ret()` is a `Lowerer` member. The buffer must be spliced into `m.body` before `out_.methods.push_back` (end of the function, about L:34512).
- **Passes over the finished tree** are recursive and order-free: `check_poison` (L:1072), `check_cycles` via `calls_in_lowered` (L:2592, 2607). Both would miss rows left outside `m.body` [read].
- `lstmts_mention` (L:36108) is used only for `__wf` methods (L:36334) [read].
- `jump()` L:22512, `label()` L:22520, `user_label()` L:22647, `user_targets_` L:37460. User labels are `l_user_...`, so `l_ret__<k>` cannot collide [read].
- **`drop_assert`:** `assert_count_` counts in lowering order (L:6083, 21196, 21207). Generating at `ret()` time keeps the numbering, but N would no longer follow printed order. I found it used only as a self-test hook (verify_main.cpp:104, test_run_tests.py:18880).
- **emit.cpp** prints statements in order with no dead-code handling. The position map is built per printed line, so metadata moves with its row [read].
- **report.cpp:221-235** sorts user errors by C position and removes duplicates, so output order does not depend on Viper line order [read].
- **Return-like logic elsewhere:** `postconditions` has two callers, `ret()` and the void fall-through (L:34469). `main`'s generated `return 0` is an ordinary `Return` at the closing brace (encode.cpp:39214-39216). I found no `ret`-like rows at a `[[noreturn]]` call.

## 6. `leave_to` for `break`, `continue`, `goto`

- `leave_to` (L:22430-22442) exits every scope above the target's depth, with `returning = false`, and writes **no contract rows** [read].
- `break` and `continue` target the depth at the loop (L:28210), so they leave only scopes opened inside the loop. A `break` in a `switch` targets the depth inside the switch body (L:22716).
- **A `goto` can leave a scope that encloses the loop.** `goto_problems` (check.cpp:11909 on) accepts any later label directly in a block enclosing the `goto`. So in `{ int c; int *p = &c; while (..) goto out; } out: ;` the exit rows of `c` are written inside the `while` [read + inferred].
- **I found no sibling false alarm there:**
  - An outward goto sets `frame` (L:28709-28717), so every open-scope cell and array is carried.
  - `struct_local_framed_in` declines on an outward goto.
  - Predicate loops refuse functions with cells or owners.
  - What loops drop is parameter places (assigned parameters, L:26530-26534), and `leave_to` never needs those.
- If the `frame` or `struct_local_framed_in` rules are later trimmed for returns, the **goto half must stay**, or this becomes a real false alarm.

## 7. Silent traps and contradictions

**`lint_viper.py` conflicts with the proposed layout** (loud in the lint, silent in the lowering):
1. **LV:21200-21210, `RO_GOTO_TARGET_RE` (LV:20793):** in a file with read-only blocks, a `goto` to any name but the listed ones is refused. `l_ret__N` is not listed.
2. **LV:20554-20557 and 21262-21265:** in a holder of a literal or read-only group, every `goto l_end` must directly follow the group rows. The skip `goto l_end` after a non-void function's `assert false` fails this.
3. **LV:20558-20565 (and the matching read-only rule from LV:21266):** the line above `label l_end` must be `assert false` or end a run of group rows. A final landing's `goto l_end` satisfies neither.
4. **LV:10037-10060 (`lint_scope_exits`, local arrays of aggregates):** a linear walk that needs an exit's `exhale` before **each** `goto l_end` and before `label l_end`, and resets after each goto.
   - The skip goto after `assert false` fails.
   - So does `label l_end` after a landing's `goto l_end`.
   - So does a landing for a return where that array is not in scope.

If the last landing falls into `label l_end` without its own `goto`, conflict 3 and the `label l_end` case of 4 go away. The skip-goto conflicts remain [inferred].

**Lint rules that stay satisfied:**
- `lint_jumps` (LV:22774): the jump is forward and leaves blocks.
- `snapshot_tail_end` (LV:5669): accepts `goto l_end` or `label l_end`.
- Leak-row placement (LV:7275-7306).

**Lint rules that go partly dead:** `return_tail_reaches_end` (LV:8031) and its users (LV:6661, 7590, 8122) admit a return's fold on demand *inside* a loop. No emitted program would need that exemption any more, and leaving it is a needless admission.

**Other traps:**
- `body_local_of` (LV:8048) requires every mention of a body-declared node variable to be inside the loop. The moved rows name formals, `res`, cells and owners, and predicate loops have no cells or owners, so I see no violation. The result assignment `res := v_n` must stay in the loop [inferred].
- **Case splits:** after a loop, `wsplits`, `bsplits_post` and `splits` are re-emitted for the code that follows (L:30450-30476). A landing reached by `goto` skips them and has only the splits from the top of the iteration (L:30187-30194). That matches a return today, but newly visible framed permissions could need more. This affects completeness only, and is worth a probe [inferred].
- The value expression is still evaluated in the loop, so `return *q;` with `q` not carried still fails. The move does not fix that.
- In the first landing's position, control would fall through from `assert false` if the skip goto is omitted.

**Corrections to the background:**
- `leak_row` is not always one row. It can emit `exm_<n>` assignments, the token row, and rows per read predicate (L:24411-24423, 24427 on).
- The `exits_of` caller at 14102 is not about returns.
- `stmt_holds_fold` and `is_predicate_loop` are in vir.cpp, not lower.cpp.
- `scope_end` order varies: owners come before cells when the scope has a cell-held owner.

**Precedent:** record 0047 item 7 already moved the leak row after `l_end` for this same reason, and states that Silicon merges the frame back at a jump out of a loop.

## Traps (short list)

1. Generate at `ret()` time; scopes are gone later.
2. Test `!loop_stack_.empty()`, not `cur_loop_` or `jump_depth`.
3. Splice into `m.body` before the method is pushed, or `check_poison` and `check_cycles` miss the rows.
4. The skip `goto l_end` after `assert false` breaks three lint rules.
5. `label l_end` preceded by `goto l_end` breaks the holder and array-exit rules.
6. `l_ret__N` is an unknown target in read-only files.
7. The array-exit lint walk is linear and assumes returns appear in body order.
8. Keep the outward-goto half of L:5353-5358, 13646-13649 and 28709-28717.
9. Landings do not get the after-loop case splits.
10. The `noreturn` path needs a landing too: its scope rows and `assert false` are part of the moved rows.

## Sites the implementer must touch

- `ret()` L:22743-22815: split after the value, emit the jump, redirect the rest.
- `struct Fn` L:2664-2717: landing buffer and counter.
- Epilogue L:34455-34481: append the landings.
- LV:20793 and 21208: the goto-target list and its message.
- LV:20554-20565 and 21262-21275: holder return rows.
- LV:10033-10060: `lint_scope_exits`.
- LV:8031-8045, 6661, 7582-7590, 8122: the in-loop return-tail exemption (tighten or leave).
- LV module text at 44-47 and 270.
- /home/matt/Documents/cerastes/cerastes/internal/encoding.md:371-372, 443, 457, 2400; records 0038 (Consequences, line 225) and 0071 (Listed limits, line 259).
- The three pins. 515 `.vpr` files under tests/ contain `l_end`; I did not count how many have a return inside a loop.
- **Optional, not required:** L:5359, 13645, 28717 (the redundant return halves).
