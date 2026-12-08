# M4.5f5 planning: trees and recursion in the code as built (2026-12-08)

Verbatim report of a read-only survey agent (Explore, no advisor) at `0d857c71`, the tip of M4.5f4: every site that
assumes one link or one nested instance, the pair rows, the call rules, a function's measure and an instance over
the result. Nothing was built or run. The plan (`.claude/plans/m4-5f5-owning-trees-and-mutual-cycles.md`) cites it by
section; its §2 items 2, 5 to 11 and Part A's plumbing rest on sections 1 to 5. E = `src/backend/encode.cpp`, C =
`src/vir/check.cpp`, L = `src/vir/lower.cpp`, V = `src/vir/vir.cpp` / `vir.h`, LV = `scripts/lint_viper.py`.

---

I couldn't find a site that would silently produce wrong Viper for a tree today. Every gap I found either refuses the program or ends in an error: some are false alarms, some are reported in the `internal` category instead of the user's terms. Each claim is tagged [R] if I read it in the code and [I] if I inferred it. E = `src/backend/encode.cpp`, C = `src/vir/check.cpp`, L = `src/vir/lower.cpp`, V = `src/vir/vir.cpp` / `vir.h`, LV = `scripts/lint_viper.py`, all under `/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5f4/`.

**What moved since `predicates.md`/`owning.md`** [R]: `instance_unit` 9609→L:9710, `link_leaf` 9621→L:9722, `predicate_decl` 9662→L:9741, `instance_rows` 9801→L:10056, `instance_call_rows` 9844→L:10127, `instance_returns` 9891→L:10231, `fold_stmt` 10015→L:10446, `check_predicate_graph` E:9064→E:9711. The notes' "E:9420" (a user predicate in `decreases`) is now `reject_call_in_annotation` at E:10066-10070. The list-spelling refusal in a function's `decreases` is new, at E:26404-26412. `instance_call_rows`' silent skip of a non-`Formal` argument is now an internal error (L:10138-10145).

## 1. "Exactly one" sites

What a second owning member needs at each site:
- **`struct_info`**, E:35423-35424: `int list_member {-1}`. E:35797-35800 refuses the second self member: "a second owning member of `S` that points to its own structure (a tree); M4.5f5, record 0071 item 1" (`unsupported_annotation`, at `right`'s `owning` attribute). E:35877 calls `add_list_predicate(..., list_member, ...)` with one index. [R] Needs a vector of members and a message change.
- **`list_shape_refusal`**, E:7197: one `self` member is skipped. A second owning `struct tree*` already passes, as a pointer to a structure. [R]
- **`add_list_predicate`**, E:7238-7263: fills the single `f->pbody.nested`. [R] Needs one nested entry per member.
- **`PredicateBody`**, `vir.h`:994-1005, 1018: "at most one nested instance", `Nested nested`, `has_nested()`. [R] This is the central change; every consumer below needs a loop.
- **`self_owning_member`**, V:2534-2545: returns the FIRST self-owning member. Its callers (E:7147, 7270, 7372; C:1319, 2127; L:4124, 4131, 5528, 21804, 28213, 28247) mostly use it as a yes/no "is this a list node" test, which still works for a tree. C:1319 uses it as "the link". [R]
- **`predicate_cycle_members`**, V:2964: comment "out-degree at most 1", follows `nested.callee` only. [R] Needs a walk over every edge (harmless for a tree's two self-loops).
- **`list_node`**, C:1279-1303: `return owning == 1;`. Its callers are the struct backstop at C:530-540 and `list_predicate_rules` at C:1308-1345 (`&node->members[nested.member] != link`, one link). [R]
- **`predicate_body_rules`**, C:1434-1470, and the named-predicate walk at C:325-326: single nested. [R]
- **Predicate body lowering**: `link_leaf` L:9722-9736 and `link_cell` L:9953-9966 use `nested.member`. `predicate_decl` L:9763-9766 emits one unit: `if (f.pbody.has_nested()) ... instance_unit(*f.pbody.nested.callee, leaf)`. [R] Needs a loop.
- **Inserted unfold (item 6)**, L:10408-10441: the guard reads `link_cell(pred, a, ...)` (the first member's cell only) at L:10429-10431. [R] Testing one cell still tells whether the node is open, because the body holds all its cells together [I]. The lint pins that member (LV:5590).
- **Fold on demand (item 8)**, L:9995-10054: one `link_cell`, one `null_instance_fold` (L:10036), one nested held row (L:10040-10042) and one liveness row (L:10044-10046). `link_text` uses `nested.member_name`. [R] Needs a loop over members.
- **Written fold**, `fold_stmt` L:10501-10546: `if (pred.pbody.has_nested())`, one null fold, one held row, one liveness row. [R] Needs a loop.
- **Measure (item 10)**, loops only. The implied measure needs `lists == 1U` (E:27387-27399); C:7956-7999 has `list_measure_rules`. These count instances in the invariants, not nested members. [R]
- **Leaks (item 12)**: the snapshot at L:10320-10341 is per instance node (`exm_L<n>__0`, `chain_ref(base, {index})`) and the row at L:21911-21958 is `x == null || x == e...`. Both are already generic per leaf. [R]
- **Store value rule (item 7)**, L:5525-5571: keyed by type, so it already works per member. [R]
- **Lint (item 14)**:
  - `PredShape.nested` holds one tuple (LV:5134-5142) and `predicate_shapes` stops at the first (LV:5244-5250).
  - `pred_body_problem` refuses "a second nested instance (a tree) is not built (record 0070: M8)" (LV:5321-5323).
  - The list declaration rule reads "nested over ITSELF through one link leaf" (LV:5790-5795); the cycle walk follows `nested[0]` (LV:5781-5790).
  - `lint_list_blocks` expects one null-fold block and exactly one named held row in a fold on demand (LV:5522-5550), one in a written fold (LV:5605-5630), and the guard with `sh.nested[1]` (LV:5588-5593).
  - `nested_edges` and `guarded_owners` keep one edge per predicate (LV:5731-5734); `getter_nested_wf` reads one (LV:14869).

  [R] Each needs a tuple of nested entries.

## 2. Pair rows and null instances

- **Where pairs are emitted.** All sites share `instance_rows` L:10083-10098. Every pair i<j of the clause list's instances gets the STRICT, unguarded row `is[i].ptr != is[j].ptr`, whatever the predicate (a user's and a list's are paired too). [R]
  - Call: L:10221 (requires instances only; ensures are skipped at L:10133).
  - Return: L:10307.
  - Loop entry and back edge: L:31690, from L:27136 and 27394.
- **The fold rows emit no pair row** (L:9995-10054, 10501-10546). [R]
- **A shared subtree** (`left == right != NULL`) would get no row of its own. The two liveness `acc`s at write make Viper's own fold fail (`fold.failed`, which maps to category `internal`, L:10047-10052) [I].
- **A leaf** (both children NULL) needs two `P(null)` units. Today only the first member's null fold runs, so for a fresh node the fold fails as `internal` [I].
- **A block site over a tree node** gets closure instances `P(t->left)` and `P(t->right)` (one per list leaf, closure loop at E:7676-7697). They are keyed (root, member) at C:2237-2243, so they are accepted [R]. But they get the strict pair row `t->left != t->right`, so every leaf is a false alarm at calls, and at returns for `ensures(r, owns_block(r))` [I].
- **The nullable unit** is `instance_unit` L:9707-9719: `acc(P(a)) && (a != null ==> acc(live(a)))`. [R]
- **Two null instances can be held.** The comment at L:9968-9971 says "Viper allows more than `write` of `P(null)`", and the list leak row tolerates `x == null` (L:21911-21913). [R]

## 3. `tree_dispose(t->left)` and `t->left = insert(t->left, v)`

- **The argument `t->left` is refused** by `instance_call_stands_alone` E:10376-10386, which checks EVERY argument (even an `int`) with `instance_call_argument_ok` E:10288-10325 (only a constant or an unmarked variable passes). [R]
  - Message: "an argument of \"tree_dispose\", whose contract holds an instance of a predicate, that is not a constant or an unmarked variable whose address is not taken (M8, decision 0069 item 4)", tag `unsupported_expression`.
  - C:2066-2093 backs it: "an argument of the call of '…', whose contract holds an instance, is neither a constant nor an unmarked variable that is not address-taken (record 0069 item 4: M8)".
  - `instance_argument` (C:1629-1712) checks the instance in the CONTRACT (`Formal`, `Result`, list leaf), not the call's argument. [R]
- **Inserted unfold.** `list_derefs` E:26909-26941 would find `Deref(MemberAddr(Local t))` and insert `unfold P(t)`; the bare-`Local` argument rule does not apply to `t->left`. But the call is refused first, so no statement is built [R/I]. `callee_atom_on_param` (E:26870-26888) ignores instances, so `f(l)` gets no unfold of `l`. [R]
- **The store is refused.** `note_assigned_call` E:30323-30337 registers only a plain local on the left. [R]
  - Message (E:10367-10374): "a call of \"insert\", whose contract holds an instance of a predicate, that is not a statement of its own (an expression statement, the initializer of a local whose address is not taken, the right side of an assignment to such a local or a returned value: M8, decision 0069 item 4)", tag `unsupported_expression`.
  - Rewriting it with locals (`l = t->left; nl = insert(l, v); t->left = nl;`) gets past these rules [I].

## 4. A function's measure over an instance

- **The list spelling is refused** in `spec_block_atom` E:26404-26412 (when `cx_.contract && annot == decreases`) [R]:
  - Message: "a block site over a list node in a function's `decreases`: a function's measure over a list is recursion (M4.5f5, record 0071 item 10)", tag `unsupported_annotation`.
  - The reader's list path, `encode_measure` E:8964-8984, is gated on `!cx_.contract`.
- **Getter measures:**
  - Read at E:8566-8573, through `getter_measure` E:8798-8841 and `finish_getter_measure` E:8846-8897 (called at E:10711), which pushes an `Instance` clause into `decreases_`.
  - Checked by C:1869-1904.
  - Lowered for the Viper function at L:32706-32722 as `low::fn(method_name(pred), {a})`.
- **Loop measures:**
  - Read by `list_measure_instance` E:8920-8942; the implied one at E:27387-27399.
  - Checked by C:7956-7999.
  - Lowered at L:27015-27040 (`w.decreases.push_back(low::fn(...))`), with the message at L:27075-27083.
- **What a method-level instance measure would touch** [R where cited, I otherwise]:
  - The method's `decreases` is lowered at L:31112-31127 with plain `lower()`, with no `Instance` branch. On an instance, `instance_node` returns the unit (L:9809).
  - The checker sends a non-getter's `decreases` through `measure()` (C:2545-2552), and an instance not in `instance_ok_` is refused at C:1746.
  - The recursive call's check is at L:17927-17944 (`termination.failed` at the call) and `explicit_termination` L:18379-18425. That calls `lex_decreases` L:16586, which builds Int-only `<` and `>= 0`.
  - The missing-measure rule (record 0013) is `require_measures_in_cycles` E:36314-36358 (`missing_decreases`). An implied measure has to fill `decreases_` before it runs. A pure self-recursion goes through E:12586.
  - The lint accepts `decreases PL(x)` only on loops (LV:6942-6955) and in getters (LV:6994). A method's line falls to the default deny at LV:6137-6143.

## 5. An instance over the result

- **Refused** in `convert_list_sites` E:8434-8436: "`r == NULL || cerastes_owns_block(r)` over a list node is refused: it is over the result (M4.5f5) (record 0071 item 5)", `unsupported_annotation`. [R]
  - `list_site_pointer` (E:8382) already accepts `Result`.
  - The lint refuses it too: LV:5847-5849. [R]
  - The checker admits a bare-result instance in an `ensures` (C:1680-1685), with key -1 (C:2264). [R]
- **A block site over the result covering a list leaf is accepted** in the closure: E:7709-7712 (`env.ensures && a->kind == Result`), C:1688-1694, the snapshot at L:10328-10340. [R]
- **`instance_returns` and the leak row already handle a bare result.** `instance_arg_value` (L:9893-9917) maps `Result` to `env.result`; `predicate_leak_rows` uses it (L:21952) with no snapshot. [R]
- **Caller side.** `instance_call_rows` skips `ensures` instances (L:10133-10136), so the result's unit comes from the callee method's postcondition [R/I]. The call must stand alone. `stmt_holds_fold`'s trigger (`calls_list_holder`, V:2563-2588) counts `ensures` instances too. [R]
- **`node_push`'s refusal** is per CONTRACT: E:8692-8713. When `cx_.instance_seen` is set, it scans both `f->requires_` and `f->ensures_` for `holds_atom`. [R]
  - Message: "an atom (`owns`, `reads`, `live`, a range or a block atom) beside an instance of a predicate in one contract (the liveness cell would be held twice: M8, decision 0069 item 4)", `unsupported_annotation`, at the first instance.
  - The checker's `only_list` is also per contract (C:2177-2199). `apply_owning_closure`'s rule E:7981-7997 is too.
  - So `requires(t == NULL || owns_block(t))` + `ensures(r, r == NULL || owns_block(r))` would pass, since both convert and no atom is left [I].

## 6. Other things a tree meets

- `owning` on a local, a parameter or a function whose pointee holds a list is refused: E:21925-21931, E:5724-5728, E:6536-6543. A `CERASTES_OWNING` result is therefore not an option. [R]
- A load through a loaded pointer gets no unfold: `list_place_root` E:26900-26907 needs a `Local` root. [R]
- A loop that dereferences a node in its condition or step is refused (E:27029-27048). [R]
- A marker or `restrict` on a contract that holds a list is refused (E:8442-8446). [R]
- A `pure` function or getter over a list is refused (E:8437-8441, C:1735-1742), so `count` must be an ordinary function with standalone calls. Its sum has no bound (list predicates have no value clause), so it would report overflow [I].
- `requires_site_stays_in_frame` (V:2604-2650) is generic for trees. [R]

## Sites to change for a tree (ordered; rough sizes)

1. `PredicateBody` (`vir.h`:994-1025) to N nested entries; 10-20 lines.
2. `struct_info`, `list_shape_refusal`, `add_list_predicate` (E:35423-35877, 7197-7263); 30-50.
3. `list_node`, `list_predicate_rules`, `predicate_body_rules`, named walk (C:1279-1345, 1434-1470, 325); 40.
4. `predicate_cycle_members` (V:2962-2989); 15.
5. `predicate_decl`, `link_leaf`/`link_cell`, `fold_on_demand`, `fold_stmt` nested rows (L:9722-9778, 9953-10054, 10501-10546), plus a guarded `l != null ==> l != r` row; 80-120.
6. `instance_rows` pair row guarded for nullable instances (L:10083-10098); about 10, but it changes committed maps.
7. `convert_list_sites` result branch with key -1 (E:8434-8450), plus the lint at LV:5847; 15.
8. Call rules for `t->left` and the store (E:10288-10386, C:2066-2093), unless temps are required; 30-60.
9. Function measure: E:26404-26412 (about 30), the implied measure in E:36314 (20), C:2545-2552 (30), L:31112-31127 (10), L:18379-18425 / 16586 (20), and the lint (20).
10. Lint nested tuple (LV:5134-5795, 5507-5630, 14869); 100-150.
11. The per-contract atom rule (E:8692-8713, 7981-7997; C:2177-2199), only if the owner wants `ensures(r, owns_block(r))`; 15.

## Traps

None of these, unchanged, is known to verify a wrong program. These are the ones to watch:
- **Result key collision.** E:8450 inserts `v->index`, and a `Result` node's index defaults to 0 (`vir.h`:627; `Builder::result` V:852-855). Simply deleting E:8434-8436 would make a result instance collide with parameter 0's in the `ensures` list: a false refusal. The user-instance reader uses -1 (E:10216-10219).
- **Strict pair rows.** Any block site over a tree node fails on every leaf, at calls and at returns of `owns_block(r)`.
- **Rows on the first member only.** If `fold_on_demand`/`fold_stmt` emit rows for one member, a shared subtree, a missing right `P(null)` or `t->left = t->right = x` surface as Viper's `fold.failed` (`internal`, L:10047-10052, 10551-10556), not as user errors.
- **Backstops blind to a second nested entry** (could go silent) [I]: C:1319-1331 and LV:5296-5330 validate only the first. LV:248-249 states that the member `k` of a unit over a loaded leaf cannot be checked from the Viper text, and `left`/`right` share a field type, so the lint cannot tell them apart.
- **Cycle walk** [I]: `predicate_cycle_members` follows edge 0 only, so it would miss a cycle through a later edge (mutual cycles).
- **Instance measures** [I]: `lex_decreases` and the method `decreases` would put an instance's unit where an Int belongs. That is a Viper type error, a tool failure.
- **Relaxing the atom rule** [I]: allowing an atom beside an instance beyond the list case reopens S56(a)'s vacuity (an infeasible contract). It stays safe only while the separation rows (L:10102-10124) cover every list instance against every block site of its clause list.
