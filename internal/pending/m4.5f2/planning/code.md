# M4.5f2 planning survey: the predicate and getter code as built, and its traps (2026-12-06)

A read-only survey by an Explore agent (Opus) of the planning session of M4.5f2, saved verbatim (the agent's final
report). Claims tagged [read] were read by the agent at the cited lines; [inferred] ones were not run. Nothing was built or
run. **Where this report and the plan (`.claude/plans/m4-5f2-recursive-predicates.md`) differ, the plan is later.**
Known differences: the forms the brief numbered F1 to F9 (and the report's F10, F11, F6b) are NOT the plan's Flips F1 to
F5; the brief's program is superseded by `port.md` (the predicate's prototype comes first); section 2 is "the traps"
the plan cites by number (trap 1 is its item 1, and so on).

---

I found no edits to make (read-only). Here is the report; every path is relative to `/home/mborland/Documents/cerastes/cerastes/`.

# Read this first: corrections to the brief

- **The program as written does not get past the front end.** The prototype of `nodes_count` uses `nodes` before `nodes` is declared. The pin comment at `tests/scalar/negative/reject_pure_contract_cycle.c:5` says this case is refused: error #20 in C++, an implicit declaration in C [read the comment; the outcome is inferred for this program]. Two fixes work:
  - put `CERASTES_PREDICATE bool nodes(struct node *n);` first (a predicate prototype is accepted: `tests/annotations/spec_functions/spec_marker_first_declaration.cpp:8` [read]);
  - or give `nodes_count` a prototype with no contract (accepted: `reject_pure_contract_cycle.c:8`, `reject_pure_mutual_recursion.c:9` [read]).
- **The list F1–F9 misses at least three forms:**
  - **F10, termination of a recursive getter.** Each layer that sees it refuses it:
    - encoder: `check_pure_cycles` reports `missing_decreases` (`encode.cpp:10421-10444`);
    - lowering: internal error when a `pure` function applies itself with no measure (`lower.cpp:31521-31529`);
    - lint: a `pg_` function must have one empty `decreases` (`lint_viper.py:5281-5283`);
    - a predicate inside `CERASTES_DECREASES` is `call_in_annotation` (`encode.cpp:8422-8424`). [read]
  - **F11, a definition check of a predicate body.** `wf_method` is skipped for every predicate (`lower.cpp:956-961`). An F4 value clause, and arithmetic in it, would get no overflow or well-definedness rows. [read]
  - **F6b, the getter's instance argument.** `nodes_count(s->head)` passes a loaded pointer for an instance parameter. That is refused separately as "M8" (`encode.cpp:9604-9611`; `check.cpp:7116-7120`, `7205-7209`) [read].
- **For both `nodes` and `stack`, F2 is the first refusal today.** `judge_predicate` judges the parameter type (`encode.cpp:8338-8345`) before the body (`:8352-8407`) [read].
- **None of F1–F9 is accepted today.** For F5 at a call: a `NULL` constant argument passes the stand-alone rules (`encode.cpp:8624-8627`, `check.cpp:1581`), then fails the `a != null` permission row (`lower.cpp:9622`) [read].
- **popn has a loop.** `fold` or `unfold` in a function that holds a loop is `unsupported_statement` (`encode.cpp:30058-30062`; backstop `check.cpp:1593-1631`) [read].
- **No cycle check sees predicates.** All three see `pure` functions only: `encode.cpp:9647-9650`, `10367-10446`; `check.cpp:7387-7451`; `lower.cpp:31816-31885`. So predicate body → getter → predicate is not detected [read].

# 1. As-built map

## (a) The predicate reader
- `read_predicate` / `judge_predicate` at `encode.cpp:8210-8409` [read]. Memoized: a placeholder `false` is set during judging (`:8216`).
- First come the declaration's own refusals (`spec_routine_clean`, `:8224`). Then every rule below reports `Diag::predicate` at `decl_position`, once (`:8229-8234`), in this order:
  1. no body (M8)
  2. weak (M8)
  3. template or lambda (M5)
  4. member (M7)
  5. `constexpr` / `consteval` (M7)
  6. variadic (M8)
  7. not exactly one parameter: none is M8, several is "M4.5f2, q548" (`:8269-8275`)
  8. type a contract cannot hold, or `restrict` (M8)
  9. not a pointer ("M4.5f2")
  10. `const` pointee (M8)
  11. pointer to pointer ("M4.5f2", `:8317-8320`)
  12. array, structure or marked member (M8, `:8324-8337`)
  13. **pointer member ("as a list node's … M4.5f2", `:8338-8345`)**
  14. body not exactly `return cerastes_owns_block(p);`: blocks/statements `:8354-8377`, a non-call such as `||`/`&&` `:8379-8383`, `owns`/`reads`/ranges (M8) `:8387-8393`, **a predicate named "nested or recursive instance: M4.5f2"** `:8394-8398`, wrong arity `:8399-8403`, atom not on the parameter `:8404-8407`.
- `predicate_function` (`encode.cpp:8475-8510`) **builds the VIR from scratch**: one parameter, `requires_ = {OwnsBlock(Formal 0)}`. The body is never encoded [read].
- Backstops in `check.cpp`:
  - `predicate_rules` (`:1247-1297`): one parameter; a pointee whose members are all scalars (`:1226-1244`; `scalar_type` excludes pointers, `:337-344`); exactly one `requires`, the block atom on Formal 0.
  - An unread predicate is refused (`:316-320`). [read]

## (b) An instance in a contract
- **Reader:** `encode_contract` marks the top-level `&&` conjuncts (`encode.cpp:7959-7972`). `call()` sends a predicate to `predicate_use` (`:19269-19271`, body `:8532-8614`). Its refusals:
  - position (`:8553-8557`);
  - no body (`:8558`);
  - markers (`:8568`);
  - arity (`:8573`);
  - `old` (`:8577`);
  - argument must be a `Formal` or, in an `ensures`, `Result`: "a loaded pointer or an offset: M4.5f2" (`:8586-8599`);
  - one instance per pointer per list (`:8600-8604`).
  - Node built by `Builder::instance`, `vir.cpp:1415-1419`. [read]
- **Contract rules:** in a contract with an instance, every atom must be an instance (`encode.cpp:8031-8050`). A getter's `requires` is checked at `:8052-8066`.
- **Calls stand alone:** encoder `:8617-8710` (dispatch `:19290`); checker `check.cpp:1547-1590`. [read]
- **Checker:**
  - `instance_node` `:1385-1421` (only nodes in `instance_ok_`, filled at `:1930-1947`);
  - `instance_argument` `:1329-1382`;
  - `instance_rules` `:1635-1700` (atoms beside an instance; markers; duplicate pointer per list; a getter's `ensures` instance). [read]
- **Lowering:** `instance_node` at `lower.cpp:9537-9558` [read]:
  - method contract: `a != null && acc(P(a), write) && acc(lvloc(block_of(a)).lv, write)`;
  - `f__wf`: just `a != null`;
  - Call/Ret: `true`.
- **Call rows:** `instance_call_rows` (`:9640-9684`), called at `:17017`, after `block_call_rows` and before each argument's `ptr_use` (`:17018-17030`). `instance_rows` (`:9612-9637`) writes, per instance:
  - `perm(P(a)) >= write`;
  - `a != null`;
  - `perm(lv) == write`;
  - then pairwise `a != b`.
- **Return rows:** `instance_returns` (`:9687-9738`), called at `:21407`.
- An instance-only clause that lowers to `true` is skipped (`:17091-17094`). [read]

## (c) `fold` / `unfold`
- **Reader:** `fold_statement` (`encode.cpp:24665-24732`). The argument must be a variable accepted by `instance_call_argument_ok`, else `unsupported_statement` (`:24706-24723`). Loop rule: `:30058-30062`. [read]
- **Checker:** statements `check.cpp:4026-4038`; argument must be a `Local` (`:1337-1351`). [read]
- **Lowering:** `fold_stmt` (`lower.cpp:9799-9829`; dispatch `:19231-19233`) [read]:
  - `unfold`: the row `perm(P(a)) >= write`.
  - `fold`: calls **`block_rows`**, the same helper `block_call_rows` (`:9831`) and the return rows (`:21347`) use. So it is not the call path itself but the same row builder, with `skip_live=true` (`:9372-9377`).
  - The rows come from `inst.a->type` (the argument's type), **not** from the predicate body.
  - Then `fold`/`unfold acc(P(a), write)` with an `internal` map entry.
- **Emitter:** `emit.cpp:341-352` [read].

## (d) Leak row
- `leak_row` (`lower.cpp:21116-21128`) → `predicate_leak_rows` (`:21132-21184`): one `forperm x: Ref [P(x)]` per read predicate. The exemption ORs `x == a` over the `ensures` instances, or is `false` at a back edge [read].
- Back edge: `:26327-26332`, only when `heap_ && loop_may_allocate(s)` [read].
- `loop_may_allocate` (`:27593-27614`) counts callees whose `ensures` hold an instance [read].
- `is_heap_program` counts any predicate (`:8619-8624`) [read].

## (e) Getters
- **Encoder:**
  - `pure_function_rules` admits a pointer-to-struct parameter only as an instance's argument (`encode.cpp:8767-8801`, `getter_instance_params` `:9726-9737`).
  - Body read by `getter_body` (`:9860-9908`; casts moved inside) and `unfolding_body` (`:9780-9856`).
  - Refusals: `loaded_read` (`:9232-9267`, peels `MemberAddr`); `getter_foreign_read` (`:9741-9775`).
  - A getter's value may apply nothing (`:9371-9379`). In the body or contract of a pure function a getter may not be applied (`:9419-9423`).
  - An `ensures` on a getter is refused (`:7978-7985`).
  - `vir::is_getter` = `pure && holds_instance` (`vir.cpp:2404-2426`). [read]
- **Checker:** `unfolding_value_rules` / `unfolding_node` (`check.cpp:1440-1506`); getter body check `:1878-1886`; application positions `:7086-7092`. [read]
- **Lowering:**
  - name `pg_<name>__<id>` (`lower.cpp:71-77`);
  - `pure_function` (`:31427-31520`): `requires` from `pf_lines`, with the instance line `acc(P(p), wildcard)` (`:30467-30477`) and no shape line for an instance parameter (`:30450-30455`); no `ensures`, because the encoder refuses one;
  - body `unfolding` (`:9562-9580`), printed with `wildcard` hard-coded (`emit.cpp:164-169`).
- **`pg_…__wf`:** assumes `block_pure` (non-null, WF, offset 0, the `lvloc` tie, lengths) at each instance argument (`lower.cpp:32675-32690`). Reads under `unf_` count as framed with no row (`:13468-13472`). [read]
- **Guard G and framing:**
  - `instance_in_view` (`:30591-30624`) keys on `cf_`'s **top-level contract instances** of the same predicate (pointer equality), in view by clause order.
  - It is used for `InstFrame` (`:30695-30713`) and `apply_guard` (`:30777-30799`); applications become `ite(G, pg(..), default)` (`:31014-31020`).
  - Framing rows `perm(P(a)) > none`: `getter_frame_rows` (`:9743-9795`), at calls (`:17095-17110`) and at returns (`:21441`).
  - In Wf mode: one `obl` row per conjunct (`:31044-31046`).
  - No keep fact (`:31636-31637`); no fact (ii) (`:31754-31756`). [read]

## (f) The direct form
`direct_form` (`encode.cpp:9992-10243`, called from `comma_value` `:27620-27622`) [read]:
- the instance must be over a parameter of the same contract;
- the value may hold only that one parameter, constants and operations;
- one getter is cached per key (`DirectForm` `:9955-9962`, `same_value_tree` `:9965`);
- `Function::direct_form` (`vir.h:1010-1012`); name `pg_unf__<id>`.

## (g) `cerastes_old_value`
- Reader: `old_value_form` (`encode.cpp:10248-10335`, called from `:21706-21708`) [read].
- VIR: `OldValue` (`vir.h:618-620`, `vir.cpp:1431-1437`) [read].
- Checker: `check.cpp:1509-1544` [read].
- Lowering: `lower.cpp:9584-9602` — `cold_` puts every `requires` instance in view; `old(…)` in Method/Ret; the `_pre` ghost in Wf (`hva_name` `:30876-30883`). `getter_apps` skips `OldValue` (`:9743-9761`). [read]

## (h) The lint (all default deny)
- `pred_body_problem` (`lint_viper.py:4974-5037`) accepts exactly one block atom's lines over `p`:
  - **F1:** `||`/`==>` fail `and_chain`, and `p != null` must appear exactly once (`:4979-4984`);
  - **F2:** the pointer leaf's WF line matches no pattern (`:5009`), and `ptr_` is refused explicitly (`:5018-5019`);
  - **F3, F4:** any other conjunct (`:5009`).
- `lint_predicates` (`:5044-5227`) [read]:
  - head `(p: Ref)` (`:4899`, `:5081-5083`);
  - **F5:** an instance needs `x != null` and the `lv` acc beside it (`:5146-5149`); weak operators refused (`:5121-5123`);
  - **F8:** fold argument must be a formal or local; `null` is refused (`:5183-5184`);
  - **F9:** `perm(P(arg))` with a heap argument, or guarded rows, match no shape (`:4905`, `:5222-5226`).
- `lint_getters` (`:5253-5384`) [read]:
  - **F6:** a second `unfolding` and `pf_`/`pg_` applications in the value (`:5326-5336`);
  - **F7:** `ensures` (`:5286-5287`);
  - **F10:** empty `decreases` (`:5281-5283`);
  - `__wf` expects exactly the `x != null` lines (`:5367`).
- `lint_pg_applications` (`:5441-…`): an application outside a method is refused, so in a function (F6) or a predicate (F4) it fails (`:5465-5466`) [read].

# 2. Traps (would go silently wrong once F1–F9 are admitted)

1. **Everything is derived from "the body is one block atom of the parameter's pointee":**
   - `predicate_decl` ignores `f.requires_` and emits `block_conj(p, params[0].type, …)` (`lower.cpp:9525-9533`); a richer VIR body would be dropped silently;
   - `fold_stmt` writes rows from the argument's type (`:9813-9819`);
   - `pg_…__wf` assumes `block_pure` (`:32686-32688`).
   - Only `check.cpp:1284-1296` (`requires_.size()==1`) and the lint guard this. [read]
2. **Non-null is assumed:**
   - `instance_node` emits `a != null` in method contracts and in `f__wf` (`lower.cpp:9551-9557`), so the body's null path is never verified;
   - `pg_…__wf` assumes `p != null` (`:32686`), so overflow in a getter's null branch goes unchecked;
   - **if `a != null` is dropped but the unconditional `acc(lvloc(block_of(a)).lv, write)` stays**, two null instances inhale the same cell twice: an infeasible precondition, so vacuous verification;
   - the pairwise `a != b` row (`:9630`) becomes a false alarm for two NULL lists.
   - [read; consequences inferred]
3. **The guard G for a nested or self application:** `instance_in_view` compares against `cf_`'s own contract instances (`:30599-30622`). Inside a getter body, `nodes_count(n->next)` gets G = `false` (other predicate) or `n.next == n`. So `ite(G, pg, 0)` **silently defines the Viper function as 0**. The loud signal is only the `__wf` row (`:31044-31046`). [inferred from read code]
4. **Helpers that count atoms only, never instances:** `contract_has_atom` / `clause_has_atom` (`encode.cpp:24556-24598`) feed:
   - `value_reads_memory` (`:9116-9145`): a getter application in a pure `requires` would not count as a memory read;
   - `getter_foreign_read` (`:9756`): an application would not count as foreign.
   - `has_atom` (`lower.cpp:346-366`) / `holds_atom` (`encode.cpp:7846-7864`) ignore instances. `a || instance` lowers to Viper `||` over `acc` (`lower.cpp:15608-15624`), which is loud; the "every atom is an instance" test (`encode.cpp:8031-8050`) does not see nested instances. [read]
5. **Nested instances are invisible to the enumerations:**
   - `collect_instances` descends only `&&` (`vir.cpp:2345-2360`), so an instance under a `||` guard (F1+F3) is not listed;
   - `AtomCollector` skips instances (`vir.cpp:1946-1949`); `guard_ok` refuses `Apply`/`Instance` (`:1888-1892`).
   - Anything keyed on `contract_instances` silently misses them: leak exemption (`lower.cpp:21144`), call/return rows, `loop_may_allocate`. [read]
6. **Re-entrant memoization:** `predicate_read_[r]=false` (`encode.cpp:8216`) and `predicate_fns_[r]=nullptr` (`:8481`) are placeholders; callers treat `nullptr` as "reported at the predicate" (`:8564-8566`, `:9809-9811`, `:24696-24698`). Reading a recursive body, or predicate → getter → predicate, would get `nullptr` with nothing reported, and `encode_contract` silently drops a null clause (`:7973-7977`). [read; outcome inferred]
7. **No cycle check sees predicates** (see the top section). Getter self-recursion is handled only as "body self-application needs `decreases`".
8. **Reads under `unf_` count as framed with no row** (`lower.cpp:13468-13472`). With loaded reads admitted (`n->next->value`), the lowering claims framing; only Silicon's function well-formedness catches it (loud, exit 3). [read/inferred]
9. **F2 in ordinary contracts today:** a pointer leaf is `acc(v_ptr_…)`, `acc(d_ptr_…)`, its flag, and `d ==> WF(v)` instead of a range (`leaf_range`, `lower.cpp:8968-8975`; suffix `ptr_…`, `:3559-3566`). `block_rows` writes it as an `internal` row (`:9440-9443`). No closure: `apply_owning_closure` reads `owning` leaves only (`encode.cpp:7531-7584`). Verified example: `tests/memory/heap_block_then_load.c:13-22`. [read]
10. **Liveness use rows:** `ptr_use` (`lower.cpp:7252-7290`) asserts `p != null ==> perm(lvloc(block_of(p)).lv) > none` in code only (`:7255`). Copying `s->head` into `n->next` (StoreE, `:14743`) needs the target's liveness (0028 item 16, record lines 308-310) — loud if missing. Also, `fold_stmt` writes no liveness row (`skip_live`), so a nested `lv` acc in a body would leave Viper's `fold.failed` (`internal`, exit 3) as the only check. [read/inferred]
11. **Same-pointer rules** (`check.cpp:2788-2830`) are checked only for contract block sites; predicate bodies skip them (`instance_rules` returns early for predicates, `:1641-1644`) [read].
12. **Unchanged by F1–F9:**
    - `held_updates` reads top-level tokens only (`lower.cpp:4335-4374`);
    - `stmt_touches` treats Fold/Unfold as touching (`:21600-21603`);
    - `writes_in` meeting a fold is an internal error (`:22449-22456`; loops are refused beside folds).
13. **The axiomatisation warning** is accepted for `pf_` names only (`silicon_output.cpp:200-204`; `run_tests.py:1114-1128`), so recursive `unfolding` gives exit 3 (loud). The record's trace notes the `recursivePredicateUnfoldings` arm is unchecked (0069 lines 333-336). [read]

# 3. Guarded atoms today
- **Accepted positions:** the right operand of `||` whose left is a guard, or either arm of `?:` (`AtomCollector`, `vir.cpp:1913-1973`). A guard holds no atom, call, quantifier, application or instance, but may read the heap (`guard_ok` `:1878-1911`; `vir.h:1233-1242`). An application in a guard is refused (`encode.cpp:9176-9201`, `:7986-7992`). [read]
- **Spellings pinned by tests:** [read]
  - `p == NULL || cerastes_owns(*p)` (`tests/memory/framed_guarded.c:9-12`);
  - `p == NULL || cerastes_owns_block(p)` (`heap_malloc_implicit.c:10`);
  - `c ? owns_block(p) : true` (`block_guard_heap_requires.c:10`);
  - `(*q > 0 ? owns_block(r) : r == NULL)` (`block_guard_heap_ensures.c:11`);
  - `p->q != NULL ? owns(*p->q) : true` (`heap_block_then_load.c:21`);
  - `*pp != NULL ? owns(**pp) : 1` (`heap_guard_ternary.c:9`).
  - No test of `!p || atom` was found; it is accepted structurally [inferred].
- **Lowering:**
  - `a || atom` → `!a ==> atom` in Method mode, only when `has_atom(b)` (`lower.cpp:15608-15612`);
  - `?:` → `ite(c, t, f)` (`:14955-14974`);
  - rows at calls and returns are put under `site_guard` (`:10936-…`, `block_call_rows` `:9863`).
  - `fold_stmt`'s `add` lambda takes no guard (`:9815-9818`). [read]

# 4. Declarations
- `contracts_of` reads `r->source_corresp.attributes` with "Contracts of every declaration are the same (must-match)" (`annotation_il.h:217-231`) [read].
- Record 0006 item 6 (lines 107-121): any declaration may carry the contract; those that do must match; a declaration without one has the function's contract; a mismatch is EDG's error at the later declaration [read].
- Whether a marker must be on the first declaration is "not decidable from the IL" (`annotation_checks.cpp:1845-1849`) [read].
- **Pins:**
  - `tests/annotations/contracts/redecl_same.cpp` (prototype + definition, renamed parameters; golden);
  - `negative/redecl_adds_contract.cpp` (`attr_redeclaration_mismatch`);
  - `spec_marker_first_declaration.cpp` (pure and predicate prototypes with no contract);
  - `scalar/negative/reject_pure_mutual_recursion.c` and `reject_pure_contract_cycle.c`: a contract-less pure prototype, then a definition with the contract, which is read; errors are reported at the definitions' lines.
  - All [read]. No verify-level test repeats a pure function's contract on the prototype [inferred from grep].

# 5. Parameter names
No test, decision record or note text about a parameter hiding a predicate or `pure` function inside a contract [read: grep]. The "shadow" tests (`tests/annotations/negative/*shadowed*`, `contract_hides_member_*`) are about loop variables and class members only [read]. A parameter named `stack` would make `stack(stack)` call a pointer: a front-end error [inferred]. Struct tags do not clash (`cell.c` has both `struct cell` and `cell`, `tests/memory/verifast/cell.c:12-18`) [read].

# 6. Size (`git show --numstat`; added/deleted lines)

| | 9b1477e1 (1a, plumbing) | fb95bd4f (Part A) | 302540e9 (Part B) |
|---|---|---|---|
| `encode.cpp` | 0 | +698 / −4 | +849 / −7 |
| `check.cpp` | +383 / −0 | +46 / −11 | +222 / −4 |
| `lower.cpp` | +58 / −2 | +318 / −36 | +343 / −13 |
| `lint_viper.py` | 0 | +316 / −3 | +460 / −19 |
| others | vir.cpp +119, vir.h +42, lowered.h +32, emit +46, selftest_cases48 +391 | emit +22, test_lint +444, selftest_cases48 +537 | annotation_checks +172 / −35, vir.* +42, test_lint +519, selftest_cases49 +864, cerastes.h +16 |
| test files added | 0 | 71 (13 `memory`, 58 `memory/negative`) | 88 (11 `memory`, 73 `memory/negative`, 4 `annotations/negative`) |
| commit total | 9 files, +1116 / −10 | 98 files, +7036 / −150 | 126 files, +10769 / −92 |

[read]
