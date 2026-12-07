# Audit A1, round 1 (soundness-auditor) — M4.5f4 session 1, diff 04dd0953..1b19b2ae

Snapshot root S = /home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5f4/build/m4.5f4/s1/audit-A1 (every `src/...:line` below is under S, lines as in 1b19b2ae). Read only; advisor not called; no process left running; scratch only under /tmp/claude-1000/a1audit/.

**Verdict: no blocking finding.** Nothing reaches the new paths from C. Four should-fix, nine nits.

## Check 1 — every trap and traversal has its branch: HOLDS, except trap 8 (one owner source missed) and trap 5 (no branch at the site, covered elsewhere)

| Site | Branch | Result |
|---|---|---|
| Trap 1 (`predicate_decl`, `predicate_leak_rows`, `is_heap_program`) | `list_predicate_rules` src/vir/check.cpp:1264-1286 (called at :2263); `predicate_leak_rows` src/vir/lower.cpp:21527-21532 | HOLDS; `predicate_decl` and `is_heap_program` (lower.cpp:8675) have no branch of their own (SF4) |
| Trap 2 (`instance_call_rows`) | src/vir/lower.cpp:9904-9911 | HOLDS |
| Trap 3 (keys) | src/vir/check.cpp:2038-2045; src/backend/encode.cpp:9575-9588 already positive, unchanged; `pf_lines` src/vir/lower.cpp:31065-31072; extra `loop_holders` find at lower.cpp:24868-24877 | HOLDS |
| Trap 4 (inserted fold/unfold) | src/vir/check.cpp:4408-4416; `fold_stmt` src/vir/lower.cpp:10075-10082; loop, lower.cpp:24878-24884; `predicate_loop_ok` src/backend/encode.cpp:26462-26472 | HOLDS; `stmt_holds_inserted_fold` (src/vir/vir.cpp:2444-2469) walks the same children as `stmt_holds_fold`; the `drop_clause` sub-site has no branch (argued unaffected) |
| Trap 5 (`writes_in` / `stmt_touches`) | none at the site | UNCLEAR as a branch; covered because every inserted statement is refused at check.cpp:4408 and lower.cpp:10075 / 24878 (SF4) |
| Trap 6 | no A1 code | see Check 4 |
| Trap 7 (`contract_atoms` skips instances) | `block_call_rows` src/vir/lower.cpp:10185-10192; `block_returns` lower.cpp:21728-21735 | HOLDS for separation rows; places and `held_keys` have no branch (argued) |
| Trap 8 (`holds_token`) | `scope_of` src/vir/lower.cpp:4204-4211; `global_owners_of` lower.cpp:4305-4308 | **FAILS in part**: `param_leaf_owners` is unguarded (SF1) |
| Trap 9 (`predicate_pointee_ok`) | src/vir/check.cpp:1323-1337 | HOLDS |
| Trap 11 (ids are deque positions) | order rule inside `list_predicate_rules`, check.cpp:1273-1285 | HOLDS |
| Traversals 1-5 (`close_leaf`/`close_struct`, `close_source`, `apply_owning_closure`, `apply_invariant_closure`, `deep_expr`, `global_closure`) | one guard in `close_leaf`, src/backend/encode.cpp:7175-7187 | HOLDS: `close_struct` is called only at encode.cpp:6644, 6661 and 7186, and descends only through `close_leaf` (7203) |
| Traversal 6 (`exempt_owned_fields`) | src/vir/lower.cpp:21422-21428, before the only recursive call (21429); root call at 21493 | HOLDS |
| Traversal 7 (`closure_leaf` / `make_closure`) | src/vir/lower.cpp:27754-27759 and 27789-27794 | HOLDS |

## Check 2 — positive identification, fail closed, names its step: HOLDS
- Every branch is an `err`, `internal_error`, or `lib_internal_error` / `reject_at` with `internal_inconsistency` set (encode.cpp:23816-23820). None accepts anything.
- The only new emission is the `PL_` name (src/vir/lower.cpp:77-81, src/vir/lowered.cpp:233-239), which needs `list_predicate`.
- The identification is `vir::self_owning_member` (src/vir/vir.cpp:2471-2482): a direct owning member whose pointee is the structure itself.
- Several lowering branches record the error and carry on (loop, `closure_leaf`, `scope_of`, `global_owners_of`). That is fail closed only through the existing `errors_` mechanism (lower.cpp:975, 2822); I did not trace it to exit status 3 in the driver.
- Step naming is missing in two messages (N8).

## Check 3 — behaviour-neutral: HOLDS (proofs reproduced, with the provenance caveat in N9)
The reader sets neither flag: there is no `list_predicate` assignment in encode.cpp, and its only `fold_stmt` / `unfold_stmt` calls (encode.cpp:26255-26256) take the default `inserted = false`. It never builds a self-owning member either: the field refusal at src/backend/encode.cpp:34707-34724 `continue`s before `add_member` (34726).

Where each new check.cpp refusal is already a refusal today:
- **Trap 9** (check.cpp:1323-1337): `predicate_signature` refuses at src/backend/encode.cpp:8743-8747, before the predicate's VIR shell is made (8786, the only `predicate = true` in the reader).
- **Key by kind** (check.cpp:2038): the reader refuses at encode.cpp:9585-9588, and `instance_argument` at check.cpp:1612-1617.
- **List predicate, list instance, inserted statement** (check.cpp:1264, 1638, 4408): the flags are never set from C.
- **Lowering side**: a non-`Formal` or non-`Local` instance argument is refused by `instance_argument` (check.cpp:1578-1617).

## Check 4 — trap 6, the six consumers: HOLDS for direct callers
`contract_instances_of` (encode.cpp:11031) has exactly six callers:
- 7999 and 8065, both in `encode_contract`
- 10889, `measure_application_ok`
- 10966, `requires_hold_instance`
- 11081, `getter_instance_params`
- 11532, the `old_value` held test

These are the six named at 61b20ca2, shifted by 10 lines. One sibling reader is outside the list (SF2).

## Findings

**Blocking:** none.

**Should-fix**
1. **SF1 — trap 8 guard misses by-value struct parameters.** /home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5f4/build/m4.5f4/s1/audit-A1/src/vir/lower.cpp:30734-30751 builds `param_leaf_owners` (decision 0055 item 6) straight into an `Fn::Scope` at 30755, not through `scope_of` or `leaf_owners_of`.
   - There is no `holds_list` guard there, and those owners reach `held_updates` and `holds_token` (lower.cpp:4428-4438).
   - A parameter `struct stack s` whose `head` owns a list node would get a `held_` ghost that reads "not held" once the block is folded into an instance.
   - Unreachable today (field refused; src/vir/check.cpp:526-533), so not blocking. From A2 on, only the reader's item 3 refusal would stand in front of it.
   - Fix: the same guard at lower.cpp:30738, plus a raw-lowering case.
2. **SF2 — a seventh reader of written instances.** `invariant_holds_instance` (src/backend/encode.cpp:10915, called at 10791) enumerates a loop's invariant attributes from the IL; its own comment says "as `contract_instances_of` reads a contract". It would miss a synthesized instance in a loop invariant. Add it to A2's / Part B's table. Trap 6 is also recorded nowhere in the A1 diff, only in il-analyst-report-3 and edg-backend-report-5 under build/; it needs to be in A2's briefing.
3. **SF3 — branches with no self-test case.** src/viper/selftest_cases53.inc has 10 check cases and 9 raw-lowering cases; none reaches:
   - `global_owners_of` (lower.cpp:4305)
   - `exempt_owned_fields` (lower.cpp:21422)
   - `closure_leaf` (lower.cpp:27754)
   - `make_closure` (lower.cpp:27789)
   
   Report 3 section 4 promised cases for "the owner enumerators and traversals 6 and 7"; only `listpl_lower_struct_local_that_holds_a_list` (selftest_cases53.inc:238) exists. No case pins `is_predicate_name` accepting `PL_x` and refusing a bare `PL_`. The two encoder branches (encode.cpp:7179, 26465) cannot be tested until A2; A2 must pin them.
4. **SF4 — survey sites covered only by the blanket check refusals.** Trap 1's `predicate_decl` and `is_heap_program`, trap 4's `drop_clause`, trap 5 entirely, and trap 7's places and `held_keys` have no branch of their own. A list predicate lowered raw gets a full `PL_` declaration through the user's path, which is the "old path" check.cpp:1264's comment says no step may fall through. This is acceptable only while `list_predicate_rules` and `instance_node` refuse everything; A3 must revisit each when it lifts them.

**Nits**
- N1. check.cpp:1264's comment says a `list_predicate` on a non-predicate "is a defect of the builder", but `list_predicate_rules` runs only under `else if (f.predicate)` (check.cpp:2261-2263), so that case is not refused. It is inert, since every consumer tests `predicate` first. Add the `err` or drop the sentence.
- N2. lower.cpp:10075: the message says "an inserted `unfold`" for an inserted `fold` too.
- N3. lower.cpp:24868-24884: no `return` after the error. With `li.instance->a == nullptr`, lowering continues and may dereference null: a crash rather than a diagnostic.
- N4. `holds_list` (lower.cpp:4119-4142) newly calls `object_leaves` on the pointee of an owning pointer local or global. `object_leaves` pushes an internal error for an array of arrays that is no matrix (lower.cpp:2947-2960). This is unreachable from C: on my two probes the base and A1 binaries give identical refusals, exit 2.
- N5. lower.cpp:10188: the message says "whose `requires` holds a list instance", but `holds_list_instance` reads both clause lists (vir.cpp:2432-2442). Conservative.
- N6. For A2: `self_owning_member` does not identify a cycle through a by-value member or through two structures. Those stay covered only by encode.cpp:34707-34724 and check.cpp:526-533. A2's lift must be exactly this predicate, or traversals 1 to 7 are unguarded for the lifted shape.
- N7. encode.cpp:26456-26459: the `!is_predicate_loop` early return precedes the new branch, so a `DoOnce` form holding an inserted `unfold` skips it. It is still caught by check.cpp:4408 and lower.cpp:10075.
- N8. The messages at check.cpp:2041 and lower.cpp:31069 do not name the step that builds them; their comments do.
- N9. Provenance: the compared `.vpr` trees are the agents' outputs from the worktree build before the format relink, not regenerated from 1b19b2ae. The orchestrator's regeneration at the commit is the decisive one, as report 4 says.

## Reproduced
- `python3 scripts/vprdiff.py build/m4.5f4/s1/base/vpr build/m4.5f4/s1/a1/vpr`, and the same against `a1-eb/vpr`: both give 8854 identical, 0 differences, 10 only in new.
- `cmp` of base/rejections.tsv and a1-eb/rejections.tsv: identical, 5002 lines.
- Frozen `build/m4.5f4/s1/a1/bin/cerastes-vir-selftest`: 4242 lowering cases, 931 rejection cases, 0 problems (base log: 4242 and 912). Its output directory is byte-identical to `base/vir-selftest` (`diff -rq` empty, 8484 files each).
- Frozen `cerastes verify` on tests/memory/negative/reject_owning_field_recursive.c and reject_owning_field_mutual.c: still exit 2, `unsupported_annotation` at the field (L9, L16).
- Probes /tmp/claude-1000/a1audit/probe/own3.c and /tmp/claude-1000/a1audit/probe/own3g.c (an owning local and an owning global pointing to a structure with an `int [2][2][2]` member): base and A1 binaries print the same refusals, exit 2.
- The frozen binaries contain the A1 message strings (`strings`).
- The six callers and the reader never setting the flags (grep).

## Not reproduced / not determined
- I did not re-run `regen_vpr.py` or `rejections.py` with the frozen binaries, nor `format.sh --check`.
- Whether the frozen binaries are built from exactly 1b19b2ae is not determined (timestamps 13:28 and 13:33 against the commit at 13:34; strings present). A rebuild from the snapshot would settle it.
- The encoder branches (encode.cpp:7179, 26465) are dead code: read, not executed.
- The path from lowering's `errors_` to exit status 3 in the driver was not traced.