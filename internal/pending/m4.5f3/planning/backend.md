# M4.5f3 planning survey: where sequences, lemmas, wands and the measure row land in the back end (2026-12-10)

A read-only Explore agent's report (Opus), kept verbatim below this line. Nothing was built or run. The plan cites its sections by number (1 types, 2 the `pure` path, 3 the M4.5f3 mentions and pins, 4 annotation statements and the registration table, 5 calls and termination, 6 loops and the unmapped error, 7 the silent traps, 8 calibration). Its section 6's wand notes are S14's.

---

I've finished the survey; nothing was edited, built or run. Every `[read: …]` path below is relative to `/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5f5/`. The main files are `src/vir/vir.h`, `src/vir/check.cpp`, `src/vir/lower.cpp`, `src/vir/lowered.h`, `src/viper/emit.cpp`, `src/backend/encode.cpp`, `src/backend/register_attributes.cpp`, `src/backend/annotation_il.h`, `src/driver/silicon_output.cpp`, `src/driver/report.cpp`, `scripts/lint_viper.py` and `scripts/viper_tokens/allowed.txt`. An earlier wand survey already exists at `internal/pending/m4.5f3/planning/cerastes-side.md` [read]; I only refer to it.

## 1. VIR's type system

**Where types are defined.** The type is `struct Type` in vir.h [read: src/vir/vir.h:71-183]. Its kind enum:
```cpp
enum class Kind { Void, Bool, Int, Ptr, Struct, Array };
Kind kind; const IntType* int_type; const Type* pointee; const StructType* struct_type; const Type* element; unsigned long long count;
```
[read: src/vir/vir.h:89-103]. `IntType` is `{name, bits, is_signed, is_enum, is_scoped, lo, hi}` [read: vir.h:57-67]. Struct values exist only between a few producers and consumers, as tuples of their leaves [read: vir.h:77-84].

**Viper-level types.** These are a separate, parameterless enum `enum class LType { Int, Bool, Ref, Perm }` [read: src/vir/lowered.h:51-57]. VIR types map to it through `ltype()`: Bool → Bool, Ptr or Struct → Ref, anything else → Int [read: src/vir/lower.cpp:193-196]. The emitter prints them in `type_name` (an exhaustive switch, then a fallback `return "Int"`) and `decl()` [read: src/viper/emit.cpp:246-265].

**Pure functions' parameter and result types.** They are `Param.type` and `Function.ret` [read: vir.h:966-983, 1053-1055], lowered to `LFunction.formals` and `LFunction.result` [read: lowered.h:337-354; lower.cpp:33205-33209].

What is rejected, with the tag:
- Result not `tk_integer`: tag `pure_function`, "it does not return `bool`, an integer or an enumeration (a pointer or a structure: M8)" [read: encode.cpp:10766-10771].
- A parameter that is not bool/int/enum, or a pointer to one, or a struct pointer used as an instance argument: tag `pure_function` [read: encode.cpp:10811-10815].
- A parameter type a contract cannot hold: tag `pure_function` [read: encode.cpp:10792-10795].
- A `restrict` parameter: tag `unsupported_annotation` [read: encode.cpp:10796-10803].
- A void result: front-end tag `pure_returns_void` [read: src/backend/diagnostics.def].
- Backstop in the checker: "does not return an integer or a bool (record 0062 item 2)" [read: check.cpp:2731-2735], plus the general parameter and result rules [read: check.cpp:2591-2665].

The message of the `pure_function` tag is `"%s" cannot be read as a pure function: %s (decision 0062)` [read: diagnostics.def].

**C type to VIR type.** `VType`, `signature_vtype` and `vtype` do the mapping; any other type is `unsupported_type`, "only integer types, bool, the enumerations and the structs …" [read: encode.cpp:54-63, 594-650, 4622; diagnostics.def]. There is no C spelling for a ghost type today [read: include/cerastes.h:55-152].

**Existing Seq/Set/Multiset/domain use.** There is none of Seq, Set, Multiset or Map:
- Nothing in `src/viper` or `src/vir/lowered.*` [read: grep, empty].
- None of the 1,200 `.vpr` files under `tests/` [read: grep, empty].

The only domains emitted:
- `domain Block` [read: src/viper/prelude.cpp:206]; 1,134 fixtures contain it.
- The per-`__wf` ghost domains `Hvq_<method>`, which hold functions only and no axiom [read: emit.cpp:383-399; lower.cpp:33573-33591].

## 2. Pure functions (record 0062) and getters (0069, 0070)

**Encoder path:**
1. `call()` [read: encode.cpp:21715] calls `application()` when in a contract or annotation [read: encode.cpp:21802-21806, 11496].
2. `read_pure()` reads the function once [read: encode.cpp:11020-11056] and runs, in order:
   - `spec_routine_clean`;
   - `pure_function_rules` [read: encode.cpp:10727-10822];
   - `function_of` [read: encode.cpp:8192];
   - `encode_pure_body` [read: encode.cpp:10955-11016], which calls `read_pure_statements` [read: encode.cpp:10826-10891], `clone_pure_expr` (parameters become `enk_param_ref`) [read: encode.cpp:10894], `first_pure_write` [read: encode.cpp:10934], and then `expr()` in contract mode or `getter_body()` [read: encode.cpp:10998, 12298];
   - `finish_getter_measure` [read: encode.cpp:9012].
3. Cycles are checked by `check_pure_cycles` [read: encode.cpp:12866], over `pure_edges_` [read: encode.cpp:9288, 11486, 11855].

**VIR:** `Function::pure` and `pure_body` [read: vir.h:1065-1070]; `Expr::Kind::Apply` [read: vir.h:586-593]; `Builder::apply` [read: vir.h:1697].

**Checker:** the pure-function rules [read: check.cpp:2681-2736], `pure_body_rules` [read: check.cpp:8565-8623] and the `application_graph` cycle backstop [read: check.cpp:8700-8766].

**Lowering:**
- `function()` dispatches to `pure_function()` [read: lower.cpp:31440-31452, 33189-33329].
- Helpers: `pf_env` [read: lower.cpp:31979], `pf_lines` [read: lower.cpp:32034], `apply_node` [read: lower.cpp:32664], `wf_method` [read: lower.cpp:33707], `wf_application_facts` [read: lower.cpp:33504], `check_function_cycles` [read: lower.cpp:33595].
- Emitted by `function()` [read: emit.cpp:502-585].

**Body forms accepted.** Exactly one `return E;`, through blocks up to depth 8, with `static_assert` and typedefs allowed [read: encode.cpp:10840-10890]. There is no `if`; `?:` inside `E` is fine (`pure_body_rules` does not refuse `Cond`) [read: check.cpp:8568-8600].

**Inside `E`:** anything an annotation expression may hold; element reads `p[e]` and `*p` through its pointer parameters; applications of read pure functions, itself included [read: internal/decisions/0062-pure-functions.md:147-151]. Refused: atom, `forall`, `old`, assignment, `++`/`--`, comma, globals, `&param`, calls of non-pure functions [read: 0062:149-151; check.cpp:8568-8600].

A getter's body must be exactly `return cerastes_unfolding(P(p), E);` [read: encode.cpp:12348-12360].

**Rejections on this path:**

| Tag | Message (abridged) | Where |
|---|---|---|
| `pure_function` | "its body is not exactly one `return E;` (a statement after the `return`: M8)", "(blocks nested too deeply)", "(an `if`, a loop, an assignment or another statement: M8)" | encode.cpp:10836-10889 |
| `pure_function` | "its body declares a local variable or a type …: M8" | encode.cpp:10869-10873 |
| `pure_function` | "its `return` has no value that can be read" | encode.cpp:10879 |
| `pure_function` | "its body is not exactly one `return E;`" | encode.cpp:10968 |
| `pure_function` | template (M5), member (M7), constexpr/consteval (M7), variadic, "its parameters cannot be read" | encode.cpp:10751-10819 |
| `pure_function` | getter forms | encode.cpp:12206, 12348-12360 |
| `unsupported_annotation` | no body in a verified file (M6) | encode.cpp:10737-10741 |
| `unsupported_declaration` | weak function | encode.cpp:10745 |
| `annotation_side_effect` | "an assignment or an increment in the body of a `pure` function" | encode.cpp:10984-10986 |
| `unsupported_expression` | returned value not of the result type | encode.cpp:11005 |
| `unsupported_annotation` | `kLoadedReadMessage` | encode.cpp:11011 |
| `unsupported_annotation` | "mutual recursion between `pure` functions (… M8, decision 0062 item 10)" | encode.cpp:12933-12936 |
| `unsupported_annotation` | a cycle through a contract | encode.cpp:12914-12919 |
| `missing_decreases` | "is recursive (it calls itself) and has no termination measure: write CERASTES_DECREASES(...)" | encode.cpp:12937-12942 |

The checker backstops add "the value of the `pure` function … holds <an old value / a permission atom / a quantifier / a write or a call / the result / an unfolding / an instance>" [read: check.cpp:8570-8610].

**Termination.** Only self-recursion in the body is allowed, and it needs a measure.
- The Viper function always gets a `decreases` line: empty when the function does not call itself, never `_`.
- A non-empty measure carries one `termination.failed` row on that line [read: lower.cpp:33250-33285].
- Each self-application in the body begins its own line with its own `termination.failed` row [read: lower.cpp:33299-33327; emit.cpp:546-584].
- A getter's measure is its instance, `decreases P_x(p)` [read: lower.cpp:33252-33265; encode.cpp:9012-9060].

**Line counts (wc -l):**
- src/backend: annotation_checks 2884, back_end 47, diagnostics 298, encode 37487, expr_tree 657, il_names 5, il_query 307, options 11, register_attributes 148, render 440, run_state 61, verify_config 168, walker 1211.
- src/vir: check 9757, lower 34695, lowered 372, vir 3581.
- src/viper: emit 626, posmap 50, prelude 345, selftest 2130.
- Headers: vir.h 1855, lowered.h 376.

## 3. Predicates: the one-pointer rule, and every M4.5f3 mention

**Where "one pointer parameter" is enforced:**
- `judge_signature`: "it has several parameters (a value parameter or a second pointer: M4.5f3, question 548)" [read: encode.cpp:9550-9556]; "its parameter is not a pointer (a value parameter: M4.5f3, question 548)" [read: encode.cpp:9588-9591].
- `predicate_use`: "with other than one argument (a value parameter or a second pointer: M4.5f3)" [read: encode.cpp:10430-10433].
- `fold_statement`: the same text [read: encode.cpp:27531-27536].
- Checker backstop: "does not have exactly one parameter (record 0069 item 1: a value parameter or a second pointer parameter is M4.5f3, no parameter at all is M8)" [read: check.cpp:1512-1517].
- The tag's message is `"%s" cannot be read as a predicate: %s` [read: diagnostics.def].

The one-argument shape is also built into the structures downstream:
- The instance has one argument: `Expr::Instance.a` [read: vir.h:607-613] and `Builder::instance(pred, arg, …)` [read: vir.h:1743].
- The Viper predicate has one formal, `LPredicate.formal {"p", Ref}` [read: lowered.h:282].
- `pred_acc` and `for_perm_pred` take one receiver [read: lowered.h:156-160].
- The emitter writes `forperm x: Ref [P(x)]` literally [read: emit.cpp:163].
- The lint's `PRED_HEAD_RE` accepts `predicate NAME(p: Ref)` only [read: scripts/lint_viper.py:4990].

**M4.5f3 mentions** (`grep -rn "M4.5f3" src/ scripts/ doc/ tests/`): 50 lines in all [read].

| Directory | Files | Lines | What they say |
|---|---|---|---|
| src | 6 | 26 | Only 5 lines are about predicates: encode.cpp:9555, 9590, 10432, 27534 and check.cpp:1516. The other 21 are "array values: M4.5f3" (structure values with more than 7 array elements): encode.cpp:635, 639, 1735, 1744, 2368, 23593, 23608, 29540, 29566, 29604; check.cpp:2613, 2653, 6762, 6889, 6893, 6919, 7082; vir.h:347; selftest_cases34/36/37.inc. |
| scripts | 0 | 0 | — |
| doc | 3 | 5 | memory.adoc:2728 (walk that keeps its list: "a list segment"), 2731 (write into the kept node), 2742 (subtree changes hands); annotations.adoc:1074 ("a value parameter or a second parameter (M4.5f3)"); examples/annotations/predicate_in_range_rejected.c:3. |
| tests | 19 | 19 | See the pins below. |

[read: each line]

**Test pins:**

Rejection pins for a predicate value parameter or a second parameter:
- `tests/memory/negative/pred_reject_two_parameters.c`: `rejected cerastes-predicate @ L13`.
- `tests/memory/negative/pred_reject_predicate_forms.c`: L77 is `value_parameter(int v)`; the file's other expected lines are M8 homes.
- `doc/modules/ROOT/examples/annotations/predicate_in_range_rejected.c`: `rejected cerastes-predicate @ L7`.
- `tests/memory/negative/pred_reject_body_range.c`: L8, home M8, but "M4.5f3's record may take one".

Must-fail limits M4.5f3 is meant to lift (error expects, not rejections):
- Lemmas: `negative/pure_check_unfold_limit.c` (`error check @ L19`), twin `pure_check_unfold_steps.c`.
- Wands or segments: `negative/own_list_loop_walk_keeps.c` (`error leak @ L26`).
- Measures: `negative/own_list_limit_loop_write_refold.c` (termination @ L22), `negative/own_tree_rec_limit_borrow_then_recurse.c` (@ L30), `negative/own_nodes_limit_loop_calls_cycle.c` (@ L31).

Verified tests that note something left out for M4.5f3:
- `insertion_sort_array.c` (long tier), `merge_sort_array.c` (long tier), `quicksort_array.c`: permutation not proved, which needs ghost sequences.
- `verifast/cell.c`: the value parameter was left out.

Six array-value pins also name M4.5f3: `struct_array_reject_limit.c`, `struct_member_array_struct_reject_forms.c`, `matrix_value_limit_eight.c`, `matrix_value_reject_reads.c`, `array_rows_struct_elem_value_limit.c`, `struct_array_reject_result_decay.c`. They and the 21 array-value lines in src need re-homing if M4.5f3 does not take array values.

No test file is named for lemma, ghost, wand or segment [read: find]. The ports the notes list (`reverse.c`, `sum_full.c`, `push_all.c`) are not in `tests/memory/verifast/` [read: ls].

There are 12 `pure_function` rejection pins in all [read: grep]. The ones a lemma or ghost-local design may touch are `scalar/negative/reject_pure_local_declaration.c` and `reject_pure_two_statements.c`.

## 4. Annotation statements and the attribute table

**How check, fold and unfold reach the back end.** The IL node is a statement of kind `stmk_empty` whose `attributes` hold an `ak_registered` attribute in namespace `cerastes`. The registration target is `s:+n!`, a null statement [read: register_attributes.cpp:15, 52-54; annotation_il.h:50-53]. The argument comes from `expr_node_from_attribute_arg` [read: annotation_il.h:124-128].

The path through the encoder:
1. `statement()` calls `check_attributes_statement` before its switch; `stmk_empty` then returns [read: encode.cpp:32862-32876, 33275-33294].
2. `annotation_statement` dispatches [read: encode.cpp:27580]:
   - fold or unfold goes to `fold_statement` [read: encode.cpp:27484], or to `list_fold_statement` for `cerastes_owns_block` [read: encode.cpp:27443];
   - `check` becomes `b_.check(c, loc)`;
   - any other cerastes attribute is `unsupported_statement` "\"cerastes::X\" here" [read: encode.cpp:27580-27637].
3. The front end checks the argument with `check_fold` [read: annotation_checks.cpp:1123-1155, 1244-1247].

**Attributes on a declaration: read today, per marker.** The marker lands on the variable (`v->source_corresp.attributes`), not on the statement:
- `declaration()` calls `check_attributes(v->source_corresp.attributes)` [read: encode.cpp:28026-28057], then reads `uninit` by `classify(a) == Annot::uninit` [read: encode.cpp:28163-28190].
- `owning` and `ref_to_uninit` go through `read_variable_markers` and `variable_markers` [read: encode.cpp:22059-22300].
- In a pure or predicate body, `uninit` is refused [read: encode.cpp:16636-16645].
- `check_attributes` skips every registered cerastes attribute (`continue`) [read: encode.cpp:4800-4806], so only readers that ask for a specific `Annot` see one. This is trap A1 in section 7.

**The registration table** (`kAttributes`, namespace `cerastes`, `RANF_CLOSED`) [read: register_attributes.cpp:42-98]:
```
{"requires", "(Xb)", "r", kContract}            {"ensures", "(R,Xb)", "r", kContract}
{"invariant", "(Xb)", "s:+i!", RAF_NO_FLAGS}    {"decreases", "(X+)", "r|s:+i!", kContract}
{"check", "(Xb)", "s:+n!", RAF_NO_FLAGS}        {"fold", "(X)", "s:+n!", RAF_NO_FLAGS}
{"unfold", "(X)", "s:+n!", RAF_NO_FLAGS}        {"owning", "?(X)", "r|v|p|d", RAF_ENTITY_ATTACHED}
{"uninit", "", "v:+a!", RAF_NO_FLAGS}           {"ref_to_uninit", "", "r|v|p|d", RAF_ENTITY_ATTACHED}
{"must_init", "", "p", RAF_NO_FLAGS}            {"not_invalidating", "", "p", RAF_NO_FLAGS}
{"predicate", "", "r", RAF_ENTITY_ATTACHED|RAF_NO_CONSTANT_EVALUATION}
{"pure", "", "r", RAF_ENTITY_ATTACHED|RAF_NO_CONSTANT_EVALUATION}
```
`kContract = RAF_ENTITY_ATTACHED | RAF_MUST_MATCH`. Argument codes: `(Xb)` one bool expression, `(R,Xb)` an optional result name then a bool, `(X)` one expression, `(X+)` one or more, `?(X)` optional [read: register_attributes.cpp:7-15].

A new attribute must also be added in these places:
- The `Annot` enum and `classify`'s name list [read: annotation_il.h:31-82].
- The macros [read: include/cerastes.h:55-89].
- The name lists `is_cerastes_name` [read: src/driver/edg_args.cpp:110] and `is_spec_function_name` [read: il_query.cpp:66-82].

## 5. Calls, and termination

**A call to a function with a contract.** `call()` [read: encode.cpp:21715]: `callee_for_call` builds `Expr::Call`, and the edge is recorded in `edges_` [read: encode.cpp:21820-21843]. Lowering `call()` [read: lower.cpp:18037] makes an `LStmt::Call` (a method call):
- Its own check is the `call.precondition` internal backstop; the user's precondition rows come before it.
- When the callee has a measure, it adds `has_termination` and a `termination.failed` row: "the recursion through this call to `f` may not terminate…", with a note at the callee's measure. Inside a cycle it also gets `explicit_termination` [read: lower.cpp:18242-18283].
- Emitted as `lhs := name(args)` with both checks [read: emit.cpp:280-304].

**A call to a pure function from code.**
- In annotation mode, `call()` routes to `application()` for a pure callee, to `predicate_use()` for a predicate, and otherwise rejects with `call_in_annotation` [read: encode.cpp:21802-21812].
- In code, `is_spec_routine(callee)` gives `spec_call_in_code` [read: encode.cpp:21814-21817]. That is `marked predicate || marked pure || is_spec_function_name` [read: il_query.cpp:83-86].
- The front end reports it first for any node not under a registered attribute's arguments (`g_exempt_nodes`) [read: annotation_checks.cpp:713-716, 2607-2610].
- The front end does not reject calls inside annotation arguments [read: annotation_checks.cpp:908-915]; the back end does.

**What would distinguish a lemma call** [inferred from the above]:
- A new `Annot` and registration row (target `r`).
- Adding it to `is_spec_routine`, so the front end refuses code calls and exempts calls under attribute arguments.
- A new branch in `call()`, active only inside a ghost statement (a new `s:+n!` attribute, or `check`).
- A VIR call form flagged ghost, lowered to an `LStmt::Call` of a body-bearing Viper method that the C program never calls.

**Termination.**
- Every verified function's method prints a `decreases` line, empty outside a recursion cycle, which Silicon also checks. Every verified function must therefore terminate (total correctness) [read: internal/decisions/0013-termination.md:52-56, 71-72; emit.cpp:442-460].
- A bodiless trusted method gets `decreases _` [read: lower.cpp:31606].
- `CERASTES_DECREASES` is required only:
  - for a function in a call cycle (`require_measures_in_cycles`, over `edges_`, which holds code calls only) [read: encode.cpp:37285-37315];
  - for every loop [read: encode.cpp:27640, 27800];
  - for a self-recursive pure function [read: encode.cpp:12937].
- Instance measures are implied by `settle_instance_measures` [read: encode.cpp:37161-37215].
- Backstops: lowering's `check_cycles` compares its components with the emitted call graph and reports an internal error on a mismatch [read: lower.cpp:2449-2492]; the lint requires a `decreases` on every method [read: lint_viper.py:16755-16775].
- A lemma recursion recorded outside `edges_` would therefore surface as an internal error, not pass silently [inferred].

## 6. Loops over a list, instance measures, the kept-walk leak, the unmapped error

**Summary** (records 0070 items 9-12, 0071 items 5-12; encoding.md:2172-2215 and 2208-2215):
- **Instance in an invariant (encoder).** `v == NULL || cerastes_owns_block(v)` is converted to the list `Instance` by `convert_list_loop_sites`. A user predicate goes through `loop_instance`. Either one is recorded in `loop_prior`/`loop_inst_vars` [read: encoding.md:2176, 2211].
- **When it is a predicate loop.** `vir::is_predicate_loop` holds when an invariant has an instance or the body or step has a `Fold`/`Unfold` [read: vir.cpp:2807]. The holders and owner rules are `predicate_loop_ok` and the `settle_*` steps [read: encoding.md:2181-2185].
- **The invariant line.** `instance_node` in `CMode::Inv` [read: lower.cpp:9856] emits `invariant acc(P(v), write) && (v != null ==> acc(lvloc(block_of(v)).lv, write))` [read: m4.5f4 build own_list_loop_walk_keeps.vpr:72].
- **Inserted unfolds.** Before each dereference: `if (v != null && perm(field) == none && perm(P(v)) >= write) { unfold … }` [read: same .vpr:79-81; fold_stmt lower.cpp:10719].
- **Entry and back-edge rows.** `loop_unit_rows` [read: lower.cpp:32197-32255] runs at entry [read: lower.cpp:27633] and at the back edge [read: lower.cpp:27891]. For each list instance, first `fold_on_demand` [read: lower.cpp:10128], then `instance_rows` [read: lower.cpp:10283]: held, non-null, liveness, then a pair row per two instances, each `permission`.
- **The measure.** The list instance alone, implied or written. In `loop()`, `w.decreases.push_back(low::fn(PL_name, {v}))` with one `termination.failed` row, "the list `n` owns may not get shorter in this loop" [read: lower.cpp:27509-27537, 27570-27579]. Emitted as `decreases PL_node__0(v_n__0)` [read: .vpr:73].
- **Leak rows at the back edge,** emitted by `loop()` [read: lower.cpp:25761]:
  1. The token row `assert forperm t: Ref [t.tok] :: <loop_token_exemption>`, "an iteration of this loop may end while it still owns an allocation that the loop does not carry to the next iteration" [read: lower.cpp:27898-27909; loop_token_exemption lower.cpp:29168].
  2. The predicate rows from `predicate_leak_rows(..., env=nullptr, &unit_rows)`. For the list predicate this is `forperm x: Ref [PL(x)] :: x == null || x == v` [read: lower.cpp:27910-27916, 22280-22313].
- **Function-end leak rows** come from `leak_row` [read: lower.cpp:22264-22276].

**Where the kept-walk leak comes from.** In `own_list_loop_walk_keeps` (m4.5f4 session-2 build, the only emitted copy I found):
- Map row 56 is .vpr line 116, `assert forperm t: Ref [t.tok] :: false`, category `leak`, at L26.
- Map row 57 is .vpr line 117, the `PL_node__0` row, also at L26.

[read: `/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5f4/build/m4.5f4/s2/lint-owner-c2/real/own_list_loop_walk_keeps.vpr` and `.map`]. The token row is the one that fails: the unfolded old node's token stays top-level and no instance covers it [inferred]. The test expects one `leak` at L26 [read: tests/memory/negative/own_list_loop_walk_keeps.c:1].

**The unmapped error at an instance measure.**
- The method's measure is built in lowering `function()`: `m.decreases_ = { PL(formal) }` [read: lower.cpp:31610-31650].
- It gets exactly one row, `m.decreases_check = Check{"termination.failed", …}` [read: lower.cpp:31666-31679]. The emitter prints it as the only check of that line [read: emit.cpp:449-459].
- That row maps one id. The driver accepts three reasons for `termination.failed`: `tuple.false`, `tuple.condition.false`, `termination.condition.false` [read: src/driver/report.cpp:185-190].
- The lint allows only `termination.failed` on a `decreases` line [read: lint_viper.py:390-397].
- Silicon's "Accessing predicate instance might fail … PL_tree__0(p_t__0)" text [read: internal/pending/m4.5f5/s4/audits/auditor-report-1.md:40-45] matches nothing in either table: no error prefix in `kErrorKinds` [read: silicon_output.cpp:19-46] and no reason pattern [read: silicon_output.cpp:56-83]. The id or the reason becomes `"unknown"` [read: silicon_output.cpp:147-189], and the run ends with "not a known kind", exit 3 [read: report.cpp:126-131]. Which table lacks it depends on the exact message, which the auditor elided [inferred].
- Mapping it needs changes in four places:
  - `kErrorKinds`/`kReasons` and `run_tests.py` `_VIPER_ERRORS`/`_VIPER_REASONS` [read: scripts/run_tests.py:979-1066], with the samples in `test_run_tests.py` [read: 16224-16452];
  - a second row on the `decreases` line [read: lower.cpp:31666-31679];
  - lint `KIND_IDS`;
  - `report.cpp`'s reason rule.

  It adds a row to every function with an instance measure [read: internal/notes/m4.5f.md:43-54].

## 7. Silent traps

**Type kinds (a new `Type::Kind::Seq`):**
- **T1.** `Type::operator==` returns true for any two types whose kind is not Array, Ptr, Struct or Int (`if (kind != Kind::Int) return true;`) [read: vir.h:166-169]. So `Seq[Int] == Seq[Ref]`. Every type comparison in `check.cpp` relies on it: `?:` arms [read: check.cpp:5768], application arguments, the pure result [read: check.cpp:2724], and `same_pure_expr` [read: vir.cpp:2032].
- **T2.** `ltype()` maps any unknown type to `LType::Int` [read: lower.cpp:193-196]. It is used for pure formals and results [read: lower.cpp:33207-33209], `hva_` ghost functions [read: lower.cpp:33391-33395], method formals, locals and temporaries [read: lower.cpp:31485-31504].
- **T3.** `inv_dummy` gives `0` for anything that is not a pointer or bool [read: lower.cpp:6272-6275]. It is the default arm of every guarded application `(G ? pf(args) : d)` [read: lower.cpp:32687, 32739, 32844, 32888, 33000] and of invariant dummies. A Seq application would get an ill-typed `0`.
- **T4.** Other "not bool, so integer" defaults: `ForallArg` [read: lower.cpp:16141] and zero fills [read: lower.cpp:1337, 1435, 1552, 1707]. `element_range`, `range_check(*t.int_type)` and `cell_suffix` dereference a null `int_type`, which crashes rather than reporting an internal error [read: lower.cpp:5958-5973, 8979, 12781, 3465-3500].
- **T5.** `LType` has no parameters, so it cannot express `Seq[Int]` versus `Seq[Ref]`. It feeds `LVar`, `LGhostFn` and `LFunction` [read: lowered.h:51-63, 288-293, 347]. `type_name` and the emitter's `expr()` are exhaustive switches, so a new enumerator fails the build: `-Wall -Werror` [read: CMakeLists.txt:29].
- **Fail closed, for comparison:** `scalar_type`/`value_type` reject unknown types [read: check.cpp:362-369, 813-820]; equality and arithmetic require Int or Bool [read: check.cpp:7652-7728]; `Type::str` is an exhaustive switch [read: vir.cpp:13].

**Expression kinds:**
- **E1.** `reads_heap` lists the heap-reading kinds (Deref, Atom, Apply, Instance) and recurses otherwise [read: vir.cpp:1990-2014]. The encoder's `value_reads_memory` works the same way [read: encode.cpp:11130-11150]. A new heap-reading kind (a list's value sequence, a lemma call) would count as reading no memory, the "reads no memory" classifier you asked about.
- **E2.** `expr_touches` is a list with `default: break` [read: lower.cpp:22787-22840]. A new memory-touching kind leaves the loop without its places.
- **E3.** `pure_body_rules` is a deny list with `default: break` [read: check.cpp:8565-8623]. A new kind is silently admitted in a pure body.
- **E4.** `closed_expr` is a deny list with a default [read: lower.cpp:30823-30846].
- **Safe:** the main dispatchers are exhaustive with no default, so a new kind fails the build [read: check.cpp:5601, 9338; lower.cpp:15960; emit.cpp:66-171]. The forall-body allow list errs by default [read: check.cpp:5511-5531].

**Statement kinds (a ghost assignment, a lemma call, package or apply):**
- **S1.** `writes_in` treats unknown kinds as an ExprStmt [read: lower.cpp:23634-23725]. A ghost local's assignment would not be recorded as a write.
- **S2.** `stmt_touches` uses `expr_touches(s->expr)` by default [read: lower.cpp:22856-22925].
- **S3.** Other walkers with defaults:
  - lower.cpp: `find_flagged` (3317), `label_depths` (20397), `collect_jumps` (20466), `collect_gotos` (20505), `exits_of` (22926), `case_checks` (30951);
  - check.cpp: `step_shape` (7385), `walk` (8893);
  - encode.cpp: `list_derefs_stmt` (27335).

  [read: each]. Exhaustive (loud) by contrast: vir.cpp:474, check.cpp:4873 and 9661, and lowering's `stmt()` at lower.cpp:20184.

**Attributes:**
- **A1.** `check_attributes` skips every registered cerastes attribute [read: encode.cpp:4800-4806], and `classify` returns `Annot::none` for a name it does not list [read: annotation_il.h:74-81]. A newly registered `lemma` or `ghost` marker on a routine or declaration that no reader asks for is ignored without a word.
- **A2.** A lemma left out of `is_spec_routine` [read: il_query.cpp:83-86] is an ordinary function: verified as a method and callable from code.
- **Safe:** statement attributes fail closed [read: encode.cpp:27586-27591].

**Leaks:**
- **P1.** The leak rows see only top-level tokens and instances. `predicate_leak_rows` writes one-argument shapes for every predicate [read: lower.cpp:22280-22450], and the emitter hard-codes `forperm x: Ref` [read: emit.cpp:163]. A wand's footprint, or an instance with a value argument, is invisible to them [read: internal/pending/m4.5f3/planning/cerastes-side.md item 2].

**Driver:**
- **D1.** A row accepts only `assertion.false`, the three termination reasons, or a marked row's expected reason [read: report.cpp:185-200]. `seq.index.negative`/`seq.index.length` (which the parser already classifies), `wand.not.found`, and `package.failed`/`apply.failed` [read: silicon_output.cpp:36-37, 61, 65-66] would each end in exit 3 unless an explicit row comes first.

**The lint** (`scripts/lint_viper.py`, 17,150 lines; 544 `def`s):
- **L1. Token whitelist.** `scripts/viper_tokens/allowed.txt` has 76 lines: 41 keywords and 29 symbols. Its header says "a new entry is a decision". It is enforced on Silicon's own parse by `token_check.py` (442 lines) and `ViperTokens.java` (569 lines) [read: allowed.txt:1-6; decisions/0067-viper-lint-row-rules-frozen.md item 17].
  - Missing: `Seq`, `Set`, `Multiset`, `package`, `apply`, `lemma`, the symbols `|` (only `||` is there), `++`, `..` and `--*`.
  - Already present: `in`, `let`, `[`, `]`.
- **L2. The bracket gate.** It is a G rule, never weakened by record 0067 [read: 0067 item 1]. It refuses every `[` except `old[label]`, a `forperm`'s `[r.f]` and the predicate forperm row [read: lint_viper.py:357-359, 16544-16551]. So `Seq[Int]`, `s[i]` and `s[i..j]` are all refused; this needs an owner decision.
- **L3. One-`Ref` predicate shapes:** `PRED_HEAD_RE`, `PRED_FORPERM_ROW_RE`, `PRED_ACC_RE` [read: lint_viper.py:4990-5003].
- **L4. `KIND_IDS`** maps each line kind to its allowed ids: `decreases` → `{termination.failed}`; there is no `package` or `apply` [read: lint_viper.py:390-397].
- **L5. Single-word type regexes** that `Seq[Int]` will not match: `lint_wf_formals` `([A-Za-z]+)` [read: 8076+], `FIELD_DECL_RE` [read: 1256], `PERM_FORMAL_RE` [read: 2585], `RESULT_PART_RE` [read: 2630].
- **L6. Function families.** A top-level function that is neither prelude nor `pf_` "applies only prelude functions" (`lint_inert_functions`) [read: 15137-15156]; `pf_`/`pg_` shapes and result tags [read: 15362, 15168, 399-411]. A Seq-valued function needs its own family and rules.
- **L7. Grammar.** `TOP_KEYWORDS` = method, function, predicate, domain, field, define, import [read: 412]. `package` and `apply` appear only as clause terminators [read: `CLAUSE_END_RE` 379-381]. The tokenizer is `TOKEN_RE` [read: 398] and the declaration parser `declarations()` [read: 469]. The gates run at 16509-16660.

## 8. Calibration from past work

| Row | Sessions | src/ + include lines | New test and example `.c`/`.cpp` files | Audits |
|---|---|---|---|---|
| M4.5e1d pure functions | 1 (2026-11-24 about 16:00 to 11-25 02:10 UTC) | +3,654/−195 without self-test cases, +5,721/−195 with them [read: `git show 68384d16:internal/status.md`]; measured +3,658/−196 without | 139 [measured]; 518 default-tier tests in the session's run [read: same entry] | rounds 1 to 4 plus 4b [read: same entry] |
| M4.5f1 predicates | 2 of 2 planned ("likely 3") [read: internal/status.md:851, 907] | +5,886/−756, of which +4,115/−749 without self-tests; scripts +7,963 [measured: 3a693769..35aeaa50] | 180 [measured] | s1: AR, A1, A, Ar, Ar2; lint AL1, AL1r, A12 and A12r (blocking), A12r2. s2: B, BL, C, three re-reads of C1 [read: status.md:860-882, 927-934] |
| M4.5f2 recursive predicates | 2 of 4 planned [read: status.md:655, 767] | +6,076/−480, of which +3,907/−432 without self-tests; scripts +9,824 [measured: 7ae625dd..c67516cc] | 240 [measured] | s1: AR, A1, A, B, C plus lint audits with three blocking routes, each re-read. s2: D and two re-reads, DL and a re-read, E, F [read: status.md:666-676, 739-745] |
| M4.5f5 trees and cycles (for scale) | 4 | — | 429 added, 13 retired [read: internal/decisions/0073-owning-trees-and-mutual-cycles.md:311-313] | — |

The status entries for M4.5f1 and M4.5f2 state no line counts; those figures are my `git diff --shortstat`/`--numstat` and `--diff-filter=A` counts.

**Where each part would land** [inferred from sections 1-7]:
- **(a) Sequences.** VIR `Type` gains a kind with an element; `LType` becomes a structure; new `Expr` and `LExpr` kinds; T1 to T5 and E1 to E3 fixed; the lint's L1, L2 and L5 changes, where L2 needs the owner.
- **(b) Lemmas.** A registration row, `Annot`, `is_spec_routine`, a `call()` branch, a VIR flag, method lowering reused, the A1 and A2 guards, and S1 to S3 for any new statement kind.
- **(c) Wands.** New `LStmt` and `LExpr` kinds, lint L1, L4 and L7, driver D1, and the leak-row question P1.
- **(d) The unmapped error.** Small, about four files plus one map row per instance measure, but it touches every instance-measure map.
