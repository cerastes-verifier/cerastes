# M4.5f4 planning survey: instance measures, Silicon's exhale modes, the two-chunk limit, sizes (2026-12-07)

Verbatim report of a read-only survey agent (Opus) at commit `c67516cc` (Silicon `6b540aa4`, silver `f02e7010`),
saved by the planning of M4.5f4 (`.claude/plans/m4-5f4-recursive-owning-fields.md`). Nothing was built or run: every
claim about Silicon's behaviour is from reading its source, and spike S58 is the test. The planner read
`Config.scala`'s `exhaleMode`, `ExecutionFlowController.scala:124-155` (the retry) and `AnnotationSupporter.scala`
(the per-method annotation, not used by the plan). What the plan does with it: section 1 and section 6's items 2, 3
and 6 are spike S58 (m), run first and without a fallback; section 3 is the plan's item 13 and Part T
(`--exhaleMode=2` for Viper files that declare a predicate, in the driver, the harness and the mutation tool);
section 5's sizes are behind the estimate of three sessions.

---

# Survey for the M4.5f4 planning: instance measures, how Silicon consumes predicate chunks, the two-chunk limit, sizes

I read the sources only; nothing was built or run. Silicon is at `6b540aa4` (2026-08-27) and silver at `f02e7010`; both are checked out in the main checkout. Path prefixes used below:
- `T/` = `third_party/silicon/silver/src/main/scala/viper/silver/plugin/standard/termination/`
- `PIP/` = `…/plugin/standard/predicateinstance/`
- `S/` = `third_party/silicon/src/main/scala/`
- `W/` = `.claude/worktrees/m4.5f2/build/m4.5f2/s2/`

All other paths are relative to the repository root.

**Bottom line**
- **Viper accepts instance measures on loops and methods.** `decreases P(x)` works on a `while` and on a method, and the plugin adds the needed domains itself.
- **Where the "nested" fact comes from.** It is inhaled at every `unfold` statement of the method, including ones inside `if` and inside loop bodies. It is never inhaled at an `unfolding` expression or at a `fold`.
- **Where a loop's measure is evaluated.** It is copied at the top of the body with no guard, and that copy needs `acc(P(n), wildcard)`. It is compared at the end of the body, only when the loop condition holds.
- **What cerastes allows today.** It refuses an instance measure on a loop or a method, and the lint refuses a conditional `decreases`.
- **Silicon's default mode cannot pick a chunk from a disjunction.** In greedy mode (cerastes passes no exhale option), Silicon cannot consume `P(c)` when the path only knows `c == a || c == b`. The mode `--exhaleMode=2` retries exactly those failed consumes in its more complete mode, which can. This is the two-chunk limit, and an inserted `if (perm(P(q)) >= write) { unfold … }` inherits it.
- **A risk for loop measures.** The value of `PI(P(x))` depends on the snapshot of `P(x)`, so a body that unfolds and refolds the next instance can break the chain of nested facts. This is my inference, not tested.

## 1. The termination plugin: instance measures in methods and loops

**(a) Accepted, and how it is checked**
- **Grammar.** `decreases (exp (, exp)*)? (if exp)?` is registered for preconditions, postconditions and invariants (`T/TerminationPlugin.scala:39-69`) [read].
- **Rewriting.** `beforeResolve` turns `P(..)` and `acc(P(..), p)` inside any decreases tuple into a predicate instance and drops the amount (`:75-111`). It walks method bodies (`case PMethod(..., pres, posts, body) => Seq(pres, posts, body)`, `:108`), so loop measures are included [read].
- **Silver's own tests.** A passing method case exists (`silver/src/test/resources/termination/methods/basic/someTypes.vpr:13-23`). The only loop case expects a failure: `methods/loops/predicates.vpr:16-38`, an always-appending loop, `ExpectedOutput(termination.failed:tuple.false)` [read]. **No passing loop with an instance measure exists in the pinned tests**, so a spike is needed.
- **At a call.** Only calls within the method's strongly connected component of the call graph are checked (`T/transformation/MethodCheck.scala:66-106,268-287`). Before such a call the plugin asserts the callee's condition, then the lexicographic tuple check against `old(caller tuple)`. Other calls only check the callee's termination condition (`:111-140`) [read].
- **Lexicographic check.** It is `(decreasing(s0,b0) && bounded(b0)) || (s0 == b0 && <rest>)` (`T/transformation/DecreasesCheck.scala:99-173`). For instances, `decreasing(l1,l2) <==> nestedPredicates(l1,l2)` and `bounded` is always true (`silver/src/main/resources/import/decreases/predicate_instance.vpr:8-17`). Nesting is transitive and irreflexive (`predicate_instance_nested.vpr:6-19`) [read].
- **For a loop.** If the method has a tuple, the plugin first emits `assert !(old(Cm) && cond) || Cloop` before the loop (`MethodCheck.scala:155-178`). The loop body then becomes (`:183-227`):
  ```scala
  Seqn(assignments :+ w.body :+ conditionAssertion :+ tupleCheck, scopedDeclarations)()
  ```
  - `assignments` are `old_W<k>_T<i> := <measure_i>` (plus `old_W<k>_C := C`).
  - `conditionAssertion` is `assert !(old_C && cond) || C`.
  - `tupleCheck` is `assert (old_C && cond) ==> lex(new, old)` [read].

**(b) No import is needed for methods or loops either** [read]
- `beforeTranslate` adds `import <decreases/predicate_instance.vpr>` when a collected tuple has a top-level instance and no domain `PredicateInstancesWellFoundedOrder` exists. It adds `int.vpr` and the others per type (`T/TerminationPlugin.scala:154-193`). Only the imported *domains* are merged (`:194-199`).
- `predicate_instance.vpr` brings `PredicateInstance` (through `pi.vpr`) and `nestedPredicates`.
- The `PI_<P>` functions are generated by `PredicateInstancePlugin.beforeVerify` as `function PI_P(formals): PredicateInstance requires acc(P(formals), wildcard)`, with no body (`PIP/PredicateInstancePlugin.scala:55-94`). This plugin runs after the termination plugin (`frontend/SilFrontend.scala:127-132`).
- Caveat: `usesPredicate` is set only for a *top-level* tuple component (`T/TerminationPlugin.scala:159-166`). An instance inside `?:` would not trigger the import [read].

**(c) Where the nested fact is recorded**
- **When the rewrite is on.** `nestedRequired` is set if the method's tuple has an instance (`MethodCheck.scala:36`) or if any loop's tuple does (`:141-143`). Then `addNestedPredicateInformation` runs over the whole transformed body (`:38-45`) [read].
- **What it matches.** It is `ViperStrategy.Slim({ case unfold: Unfold => generateUnfoldNested(unfold.acc) }, BottomUp)` (`T/transformation/NestedPredicates.scala:34-37`). It therefore rewrites every `unfold` statement, including ones nested in `if` or loop bodies (from the strategy shape [inferred]). The `if`-nested case is backed by `someTypes.vpr`'s recursive call under an `if` [read].
- **What it never matches.** `Unfolding` expressions and `fold` are never instrumented in methods [read].
- **What the rewrite emits.** It becomes `varP := PI(P(args)); unfold acc; <walk of the body with formals := args>` (`:46-71`). The walk handles these shapes (`:82-121`) [read]:
  - `acc(Q(e))` gives `varC := PI(Q(e)); inhale nestedPredicates(varC, varP)`;
  - `==>` gives an `if`;
  - `?:` gives an `if`/`else`;
  - any other binary or unary operator is walked on both operands;
  - anything else (`let`, function applications) gives nothing.
- **For `own_node`.** The body `p != null ==> (… && acc(own_node(p.next)) …)` yields `if (q != null) { varC := PI_own_node(q.next); inhale nested(varC, varP) }` after the unfold, where `q.next` is held [inferred].

**(d) Well-definedness, null, the conditional form**
- **The copy needs the instance.** `PI_P(n)` requires `acc(P(n), wildcard)` (`PIP/PredicateInstancePlugin.scala:66-76`). The copy at the top of the body is unconditional, even with a tuple condition (`MethodCheck.scala:185-202`) [read]. The end check is guarded by `old_C && cond` (`:216-225`; `DecreasesCheck.scala:89-94`) [read].
- **Plain `while (n != null)` is safe at the end.** It would never evaluate `PI(P(null))` there [inferred].
- **cerastes's emitted loop shape changes that.** It writes `while (n != NULL)` as `while (true)` with `if (!(((v_n__1 != null) ? 1 : 0) != 0)) { goto l_brk__2 }` (`.claude/worktrees/m4.5f2/build/vpr/tests/memory/verifast/popn.c.c23.vpr:555-562`; `tests/viper-smoke/memory/s57_d_popn.vpr:386-394`). So the end check is under `true` and runs at every back edge, including `n == null` [inferred].
- **That is fine because the null instance is held.** `P(null)` is a held, nullable chunk, and the back-edge row `assert perm(P_nodes__1(v_n__1)) >= write` precedes the check [inferred]. The plugin's check is placed after the whole body, so after cerastes's back-edge and leak rows (`:227`) [read]. A `goto` out of the body skips it [inferred].
- **No separate check at loop entry**, apart from the method-level condition check above [read].
- **Conditional form.** `decreases P(n) if n != null` exists (`T/TerminationASTExtension.scala:45-65`). The condition must hold again at the end of the body (`MethodCheck.scala:218-221`), but it does not guard the copy, so it does not help well-definedness [inferred]. cerastes's lint refuses a conditional `decreases <measure> if <condition>` (`scripts/lint_viper.py:40-43`) [read].
- **A failed `PI` precondition** reports `predicateinstance.no.access` (`PIP/PredicateInstanceErrors.scala:13-22`; `PIP/PredicateInstancePlugin.scala:105-122`). No map row explains that id, so the run exits 3 (`src/driver/report.cpp:143-156`) [read + inferred].

**(e) Tuples mixing an instance and integers**
- Allowed. Components are compared position by position; a type mismatch at a position gives `false` (`DecreasesCheck.scala:144-146`). Both imports are added (`TerminationPlugin.scala:182-193`) [read].
- A measure `own_node(n), k` falls through to `k` only when the two `PI` values are *equal*. That needs the same snapshot of the instance (§6) [inferred].

**(f) What cerastes emits today**
- **Loops.** Always one `decreases <measure>` line with `termination.failed` (`src/viper/emit.cpp:315-329`). It is lowered at `src/vir/lower.cpp:26468-26512`. Examples: `decreases v_n__1 - v_i__2` (`s57_d_popn.vpr:329`) and `decreases (v_n__1 == v_n__1) ? pg_nodes_count__0(v_n__1) : 0` (emitted `popn.c.c23.vpr:558`) [read].
- **Methods.** `decreases _` when bodyless or trusted; otherwise `decreases` plus the measure, possibly empty (`emit.cpp:442-460`; `lower.cpp:30524-30552`). Example: `decreases (((p_n__0 == p_n__0)) ? pg_nodes_count__2(p_n__0) : 0)` (`s57_e_sum.vpr:70`) [read].
- **Getter functions.** Always a `decreases` line (`emit.cpp:532-545`). The instance measure is lowered as `low::fn(method_name(callee), {a.e})`, giving `decreases P_nodes__0(p_n__0)` (`lower.cpp:32087-32102`; `s57_d_popn.vpr:47`) [read].
- **The `(G ? pg(a) : 0)` form** is record 0070's (`internal/decisions/0070-recursive-predicates.md:349-350`) [read].
- **A written instance measure on a loop or method is refused.** The reader reports `call_in_annotation` with the note "(a predicate in a `decreases`: M8, record 0070 item 12 applies a getter alone)" (`src/backend/encode.cpp:9420-9422`) [read].

## 2. Evidence already in the repository

**The 30 S57 fixtures** (`tests/viper-smoke/memory/s57_*.vpr`, 14,584 lines in all) [read]. Lines, with bytes in parentheses:
- `a_kept_nodes_fail` 584 (55,135); `a_missing_fold_fail` 570 (52,413); `a_pop_no_count_fail` 585 (55,091); `a_pop_no_count_isolated_fail` 549 (52,271); `a_push_no_bound_fail` 583 (54,850); `a_push_no_bound_fold_fail` 549 (52,219); `a_stack` 586 (55,316); `a_use_after_fold_fail` 591 (55,365); `a_wrong_count_fail` 588 (55,287)
- `b_self_apply_fail` 96 (10,169); `b_termination` 96 (10,175)
- `c_pos_wrong_fail` 119 (11,320); `c_step_wrong_fail` 119 (11,315); `c_unfold_facts` 119 (11,498)
- `d_dispose_drop_fail` 674 (61,386); `d_dispose_last_unfold_fail` 684 (63,694); `d_dispose_measure_fail` 686 (63,683); `d_dispose_measure_nolower_fail` 686 (63,838); `d_no_instance_fail` 667 (61,708); `d_popn` 686 (63,999); `d_popn_leak_instance_fail` 689 (63,977); `d_popn_measure_fail` 685 (63,375); `d_popn_oblig_fail` 686 (63,846)
- `e_measure_const_fail` 340 (34,994); `e_measure_nolower_fail` 340 (35,093); `e_self_call_fail` 305 (31,356); `e_sum` 340 (35,075)
- `f_unguarded_liveness_infeasible` 108 (11,488); `f_unguarded_liveness_one_fail` 106 (10,744); `f_vacuity_fail` 1,168 (97,510)

**`s57_d_popn.vpr`, the popn loop** (`f_stack_popn__9`) [read]:
- Entry rows 319-322: `assert perm(P_stack__1(v_s__0)) >= write` / `v_s__0 != null` / `perm(lvloc(block_of(v_s__0)).lv) == write` / `perm(P_stack__1(v_s__0)) > none`.
- Unit line 325: `invariant (v_s__0 != null) && acc(P_stack__1(v_s__0), write) && acc(lvloc(block_of(v_s__0)).lv, write)`.
- Measure 329: `decreases v_n__1 - v_i__2`.
- Back edge: rows 341-344, then leak rows 345-347: `assert forperm t: Ref [t.tok] :: false`, `assert forperm x: Ref [P_stack__1(x)] :: (x == v_s__0)`, `assert forperm x: Ref [P_nodes__0(x)] :: false`.
- Method end: leak rows 358-360.

**`s57_d_popn.vpr`, the dispose loop** (`f_stack_dispose__7`) [read]:
- Entry rows 383-385 (held, liveness, `> none`).
- `while (true)` at 386; unit line 388: `invariant acc(P_nodes__0(v_n__1), write) && ((v_n__1 != null) ==> acc(lvloc(block_of(v_n__1)).lv, write))`.
- Measure 389: `decreases (((v_n__1 == v_n__1)) ? pg_nodes_count__2(v_n__1) : 0)`.
- Break 392-394; the held row and `unfold` 395-396.
- Back-edge rows 417-419, then leak rows 420-422 (`forperm x: Ref [P_nodes__0(x)] :: (x == v_n__1)`).
- After the loop: held row and `unfold` 425-426; method-end leak rows 440-442.
- The emitted version adds `assert perm(P_nodes__1(v_n__1)) <= write` before its `forperm` (`popn.c.c23.vpr:590-591`). Record 0070:353-355 explains the difference.

**`s57_e_sum.vpr`** has no loop [read]:
- Method measure 70: `decreases (((p_n__0 == p_n__0)) ? pg_nodes_count__2(p_n__0) : 0)`.
- Held row and `unfold` 80-81.
- Call rows 91-94 before `t__1 := f_nodes_get_sum__11(v_next__2)` at 95.
- Fold rows 116-118 and the `fold` at 119; return rows 122-127.
- Leak rows 131-133: `… [P_nodes__0(x)] :: (x == p_n__0)`.

**No instance is the measure of a method or a loop anywhere** [read]:
- All 30 `decreases … P_` lines in `tests/viper-smoke` (1,057 files) are the getter's `decreases P_nodes__0(p_n__0)`.
- The worktree's 480 regenerated `.vpr` files hold 327 such lines, all function measures.
- The main `build/` has no `.vpr`; the full regenerations were deleted at the close (`internal/status.md:81-82`).

**No `if (…perm(P_…)…)` anywhere** in either set [read]. A field's `perm` does appear in `if` conditions: ending asserts (`s41_c_main_holds_unnamed_leak_fail.vpr:296`) and read-guarded case splits `if (perm(r.f) > none && ... && split) { }` (`lower.cpp:26914-26937`).

## 3. How Silicon consumes predicate chunks

**(a) The options, as defined at the pin** (`S/Config.scala`) [read]
- `--exhaleMode` (`:557-561`): "Exhale mode. Options are 0 (greedy, default), 1 (more complete exhale), 2 (more complete exhale on demand)."
  - It falls back to `--enableMoreCompleteExhale`, else greedy (`:572-579`).
  - It cannot be combined with `--maskHeapMode` (`:778-782`).
- `--exhaleModeQP` (default 1) applies to quantified permissions only (`:563-586`).
- `--enableMoreCompleteExhale` (`:531-537`): "Warning: This option is deprecated. Please use 'exhaleMode' instead. Enables a more complete exhale version."
- `--moreJoins` (`:551-555`, default Off): "0 (off): No additional joins / 1 (impure): Immediately join all branch on impure conditionals / 2 (all): Join all branches when possible" (`:861-870`).
- `--numberOfErrorsToReport` (`:594-598`, default 1): "Number of errors per member before the verifier stops. If this number is set to 0, all errors are reported."
- `--parallelizeBranches` (`:615-619`, default false): "Verify different branches in parallel."
- **Heuristics.** There is no case-split option for non-quantified chunks. There are only:
  - `--disableChunkOrderHeuristics` (quantified chunks, `:499-504`);
  - `--conditionalizePermissions`: "…rewrite \"b ==> acc(x.f, p)\" to \"acc(x.f, b ? p : none)\"" (`:699-705`);
  - `--stateConsolidationMode` (`:875-889`).

**(b) What cerastes passes** (`src/driver/silicon.cpp:134-144`) [read]:
```
java -Xss128m -jar <jar> --z3Exe <z3> --numberOfErrorsToReport 0 --numberOfParallelVerifiers <n> <file.vpr>
```
So the exhale mode is greedy, `moreJoins` is off, `maskHeapMode` is off, and there are no plugin flags.

**(c) Two chunks `P(a)`, `P(b)`, and a path that knows only `c == a || c == b`**
- **Greedy mode fails.** `findChunk` first tries literal arguments, then the first chunk whose argument equality the prover proves (`S/rules/ChunkSupporter.scala:270-318`). Neither equality is provable, so the result is `Incomplete` and a failure "consuming chunk" (`:130-146`) [read]. `tryOrFail` consolidates and retries once, greedily again when the mode is 0 (`S/rules/ExecutionFlowController.scala:124-141`). Consolidation cannot merge `a` with `b` [inferred]. The result is insufficient permission.
- **Every consumer takes this path:**
  - `exhale` (`S/rules/Executor.scala:470-472`);
  - `unfold` (`Executor.scala:631-643`, then `S/rules/PredicateSupporter.scala:205`, then `S/rules/HeapSupporter.scala:603-628`);
  - a call's precondition (`Executor.scala:535`; `S/rules/Consumer.scala:262`);
  - a function's `wildcard` precondition such as `PI_P` or `pg_` (read-only mode, `ChunkSupporter.scala:172-177`; `S/rules/Evaluator.scala:651-652`) [read].
- **Mode 1 succeeds.** The flag is on from the start (`S/verifier/DefaultMainVerifier.scala:357-364,420`). `actualConsumeComplete` takes `Ite(c==ch.args, min(ch.perm, needed), 0)` from each chunk and asserts that nothing is still needed (`S/rules/MoreCompleteExhaleSupporter.scala:280-427`) [read]. With the disjunction that assertion holds [inferred]. The snapshot is a summary `ss` with `(c==a && perm>0) ==> ss == snap_a` (`:98-150`). Mode 1 applies to every non-quantified consume *and lookup*, fields included (`ChunkSupporter.scala:125-128,236-237`) [read].
- **Mode 2: greedy first, more complete on retry.** Only an action whose own greedy attempt fails fatally (`!localActionSuccess && isFatal`) is retried after consolidation with the more complete mode. The flag is restored in the continuation (`ExecutionFlowController.scala:124-155`) [read].
  - **A consume that greedy already satisfies does not change** [read].
  - In must-fail tests, a consume that fails greedily would now be retried, so the reported errors could change [inferred].
  - A per-method alternative is the annotation `@exhaleMode("2")` / `"mceOnDemand"` (`S/supporters/AnnotationSupporter.scala:42-55`) [read]. The lint's token table would have to admit it [inferred].

**(d) `perm(P(c))` with several chunks** is the sum `PermPlus(q, Ite(args == ch.args, ch.perm, NoPerm))` over every chunk of `P` (`HeapSupporter.scala:374-381`), on the partially consumed heap (`Evaluator.scala:427-432`) [read]. For quantified predicates it is a permission-map lookup instead (`HeapSupporter.scala:336-373`) [read].

**(e) After a failed assert**
- **Pure assertion: Silicon continues.** At retry level 0 and with further errors reported (always, given `0`; `S/verifier/Verifier.scala:51-52`), it assumes the asserted term and continues: `v2.decider.assume(t, …); failure combine QS(s3, v2)` (`Consumer.scala:424-433`) [read].
- **Permission consume: the path stops** (`ChunkSupporter.scala:144-146`) [read].
- **`assert false` ends the path** (`Executor.scala:474-481`) [read].

## 4. The two-chunk limit as recorded

**Where it is written**
- **Record 0070** (`internal/decisions/0070-recursive-predicates.md:383-388`): "Silicon goes on under the failed row's assumption, a disjunction over the instances it holds, which it cannot use for the invariant's own check: the run reports the user's `permission` row and an `internal` error (exit 3), never 'verified'. An ending assert does not help (the surviving path assumes the same). The same class stands at a call's and a `fold`'s held row."
- **Notes:** `internal/notes/m8.md:451-454` [read].
- **Handoff Q-S2-1:** `internal/handoff.md:143-155`. The owner's answer is at `:157`: "M4.5f4 and if it's too large a row of its own." [read]
- **Audit D, item 2** (`W/auditor-report-D.md:15-19`): the problem is in `loop_unit_rows` (a plain `emit_assert`). The audit names the same class at a call (`u3_call_two_chunks.c`) and at a fold (`t2_ordinary_overwrite_link.c`). Its proposed fix was `emit_ending_assert` plus a test with two instances [read].

**The reproducers** [read]
- The auditor's two probes lived in a scratchpad that no longer exists.
- The pre-registered test `pred_loop_entry_two_chunks_not_held.c` was withdrawn without a run (`W/orchestrator-state.md:180`).
- Kept: `tests/memory/negative/pred_loop_back_edge_two_chunks_dropped.c`. It expects one `permission` error at L75, which is the case outside the limit, since `a != b` makes the assumption infeasible.
- Self-tests at `src/viper/selftest_cases52.inc:604-627`: `pl_two_instances`, `pl_two_chunks_unit_row_fails_at_entry` (`d = NULL`) and `pl_two_chunks_unit_row_fails_at_back_edge`.
- The case that still exits 3, "a pointer the function knows nothing about (an unheld parameter)" (`:605-606`), has no test.

**What was tried and reverted** [read]
- The ending form at `lower.cpp:18384-18398`: `if (!(cond)) { assert false }`. It was decided at 03:27Z (`W/orchestrator-state.md:155-158`).
- At 03:52Z: "FIX 2 DOES NOT WORK: the surviving path assumes the same fact (a disjunction over two chunks)" (`:175-177`). It was reverted at 03:55Z (`:182`), and the comment at `lower.cpp:31054-31055` records why.

**The rows involved** [read]
- The held row `perm(P(a)) >= write`, followed by the non-null, liveness and pair rows, all built by `instance_rows` (`lower.cpp:9801-9840`).
- They are used at loop entry and at the back edge (`loop_unit_rows`, `lower.cpp:31056-31091`) and at calls (`instance_call_rows`, `:9843ff`; `s57_e_sum.vpr:91`).
- The fold rows have the form `assert (v_n__2 != null) ==> (perm(P_nodes__0(loc(member(v_n__2,0),0).v_ptr_struct_0_node)) >= write)` followed by the `fold` (`s57_d_popn.vpr:190-193`).
- The held row before an `unfold` (`s57_d_popn.vpr:148-149`) has the same form; the audit does not name it [inferred same class].

**The mechanism** [inferred]
1. A failed row is assumed: `ite(c==a,1,0) + ite(c==b,1,0) >= 1`. This is satisfiable.
2. Silicon's own check that follows (the invariant's establishment, the call's precondition, the fold) consumes greedily and fails.
3. That check is mapped `internal`, so the run exits 3.

With one chunk the assumption is infeasible and the rest of the path is vacuous (`internal/status.md:320`).

**The holder case split today** [read]
- A no-op `if (<cond>) { }` (`emit.cpp:355-357`; `lower.cpp:23858-23876`) between holders and places: liveness cells, blocks, cells (`lower.cpp:25804-25833`). Common lines in fixtures:
  ```
  if (v_t__0 == hb_v_t__0__0) { }
  if (lvloc(block_of(p_pp)) == lvloc(block_of(eb_1))) { }
  ```
- A predicate loop has no places (they are refused, `lower.cpp:25368-25413`). So its holders get no split: the S57 dispose loop has none [read].
- **No split today is over which held instance a pointer names** [inferred].

## 5. Sizes, to calibrate the estimate

Lines added/removed per session, summed over the session's own commits (`git show --numstat`). The other commits in the ranges (docs, vlibc, EDG) are excluded. "Self-test" means `src/viper/selftest_cases*.inc`.

| Session | `encode.cpp` | `check.cpp` | `lower.cpp` | `vir.h` | `lint_viper.py` | `test_lint_viper.py` | self-test `.inc` | other `src/` | new `tests/` files (of which `viper-smoke`) | new doc examples |
|---|---|---|---|---|---|---|---|---|---|---|
| f1 s1 | +725/−33 | +434/−16 | +376/−38 | +42/−4 | +365/−7 | +457/−0 | +935/−35 | +269/−8 | 103 (32) | 0 |
| f1 s2 | +849/−7 | +222/−4 | +343/−13 | +20/−1 | +460/−19 | +519/−1 | +864/−0 | +234/−40 | 96 (0) | 13 |
| f2 s1 | +1383/−191 | +359/−44 | +596/−154 | +69/−4 | +970/−85 | +1286/−23 | +1455/−210 | +99/−5 | 166 (30) | 3 |
| f2 s2 | +616/−57 | +339/−61 | +371/−109 | +39/−12 | +679/−16 | +793/−15 | +1016/−140* | +243/−2 | 88 (0) | 13 |

\* includes the layout-only commit `2176084e` (+286/−94).

**Timeline per session** (git times converted to UTC; state logs) [read]
- **M4.5f1 session 1:** Commit 0 at 15:49Z, R 16:05Z, 1a 16:27Z, L1 17:20Z, 1 at 19:21Z, close 21:08Z (about 6 h).
  - Audits: AR, A1, A, Ar, Ar2, AL1, AL1r, A12 (blocking), A12r (blocking), A12r2. That is 10 (`internal/status.md:299-304`).
  - Start-up reading about 100 KB (`:336-337`).
  - Full check 1 h 43 min on the box, 24 jobs, long tier (`:323-325`).
- **M4.5f1 session 2:** Commits 2 and 3 at 06:37Z, close 08:38Z, with a 5.5 h outage inside (`:237-240,276`).
  - Audits: B, BL, C, and C1 with three re-reads (`:242-249`).
  - Start-up reading about 172 KB (`:276-279`).
  - Full check 1 h 57 min on the box, 24 jobs (`:265-267`).
- **M4.5f2 session 1:** start 15:20Z, reading done 15:24Z, 93.3 KB (`:135-136`). R at 16:22Z, 1a 16:43Z, Commit 1 at 18:24Z ("about 3 hours", `:97`), Part B snapshots 19:42Z and 20:15Z, Commits 2 and 3 at 22:49Z, close 00:24Z (about 9 h).
  - Audits: AR, A1, AL (blocking), A, A-fix, B, C, BL (blocking), BL-fix (blocking), BL-sweep. That is 10 (`W/../s1/orchestrator-state.md:56-361`).
  - Full check 22:51Z–00:23Z on the box, 48 jobs, long tier (`internal/status.md:98`).
- **M4.5f2 session 2:** start 00:34Z (the reading list is at `W/orchestrator-state.md:8-9`; no size is recorded). Part D (Commit 4) at 04:29Z, about 4 h including audits D and DL. Part E (Commit 5) at 04:46Z, written in parallel between 03:08Z and 04:03Z. The Fable limit paused work from 04:46Z to 08:00Z. Part F (Commit 6) at 08:17Z, Commit 4b at 08:23Z, close 08:30Z (about 8 h).
  - Audits: D, D re-read, D second re-read, DL, DL re-read, E, F. That is 7 (`internal/pending/m4.5f2/s2/README.md:9-25`).
  - Full check 04:48Z–06:38Z on the box, 24 jobs, long tier (`internal/status.md:31-35`).

## 6. Surprises

1. **The inserted `if (perm(P(q)) >= write) { unfold … }` inherits the two-chunk limit.** The then-branch only knows the sum of `ite`s, so a `q` that is not literally or provably one chunk's argument makes the greedy `unfold` fail as `unfold.failed` (`internal`, exit 3). The way out is `--exhaleMode=2` or the per-method annotation (§3c) [inferred].
   - It is sound: a pure branch adds only its condition. When the guard is false the later rows fail closed [inferred].
2. **Every `unfold` gets a `PI` evaluation once any measure in the method is an instance.** That includes inserted unfolds and unfolds of other predicates. Each is a read-only greedy check with the same limit. Its failure id `predicateinstance.no.access` is unmapped, so the run exits 3 (`NestedPredicates.scala:46-65`; `report.cpp:151-156`) [read + inferred].
3. **The value of `PI` depends on the snapshot.** A function application is `App(f, stateArgs ++ tArgs)` built from the snapshot of its precondition (`Evaluator.scala:653-667`). The term factory simplifies `First(Combine(a,b))` but not `Combine(First s, Second s)` back to `s` (`S/state/Terms.scala:2204-2207`; `$Snap` is a datatype, `S/../resources/preamble.smt2:13-15`).
   - After an unfold and refold of the next instance in the loop body, `PI(own_node(next))` may differ from the `varC` recorded at the unfold. A `fold` records no nested fact. The likely effect is a termination failure (incompleteness) [inferred]; **a spike should test a loop whose body refolds.**
4. **Silicon does not join branches here.** `moreJoins` is off by default and cerastes passes nothing (`DefaultMainVerifier.scala:371-375`).
   - Each inserted `if` costs two feasibility checks (`S/rules/Brancher.scala:54-69`). An undecided condition doubles the paths up to the method's end [read + inferred].
   - The `perm` term grows with the number of held chunks (`HeapSupporter.scala:375-380`). Short-circuit `&&` is joined locally (`Evaluator.scala:1459-1490`) [read].
5. **`forperm` and null instances** [read]
   - `forperm` over a non-quantified predicate visits every chunk with positive amount, a `P(null)` chunk included (`HeapSupporter.scala:934-956`). It does not make `P` a quantified resource (`silver/.../ast/utility/QuantifiedPermissions.scala:73-88`).
   - Two `P(null)` chunks merge into one with amount 2, which `forperm … :: x == null` does not catch. That is why the `perm(P(a)) <= write` row exists (record 0070:347-348; `popn.c.c23.vpr:590`). The final `unfold` of `own_node(null)` after a freeing loop must still be inserted (`s57_d_popn.vpr:425-426`) [inferred].
   - If a program ever quantifies over `own_node`, its `perm`, consumes and `forperm` switch to the quantified-chunk path, whose mode is more complete by default (`Config.scala:581-586`) [read].
6. **Mask-heap mode** is off by default and cannot be combined with any exhale-mode option (`Config.scala:539-543,778-792`) [read].
7. **Silver's pinned tests do not show a loop with an instance measure that passes** (§1a) [read].
