# M4.5f2 planning survey: the pinned Silicon and silver on predicate-instance measures, the recursive-unfolding arm,
# the axiomatisation warning, limited functions and predicate permissions (2026-12-06)

A read-only survey by an Explore agent (Opus) of the planning session of M4.5f2, saved verbatim (the agent's final
report). Claims tagged [read] were read by the agent at the cited lines; [inferred] ones were not run. Nothing was built or
run. **Where this report and the plan (`.claude/plans/m4-5f2-recursive-predicates.md`) differ, the plan is later.**
Known differences: none in substance; the planner also read `MethodCheck.scala:141-233` (a loop's measure is copied at
the top of the body and checked at its end; a method's caller measure is read under `old`). The Viper in the brief
is a sketch, not the emitted style: spike S57 writes the emitted style.

---

# Survey of the pinned sources for predicate-instance measures in cerastes's pg_ functions

Pinned commits: Silicon `6b540aa4`, silver `f02e7010`. Silver paths below are relative to `third_party/silicon/silver/src/main/scala/viper/silver/`, and Silicon paths to `third_party/silicon/src/main/scala/`.

**Bottom line:**
- `decreases P_nodes(n)` is accepted, and the termination plugin adds the needed well-founded-order domains by itself, so no `import` line is needed.
- The `nestedPredicates` fact is generated under an implication and does not depend on `wildcard`.
- The termination plugin never looks at predicate bodies.
- The `recunf` arm cannot be reached with this program's shape.
- I expect no "Could not resolve expression" warning for either function (about 80% confident).
- The postcondition is assumed at the recursive application.
- A predicate held with amount 2 is a consistent state.

## 1. Predicate-instance measures in the termination plugin

**(a) Syntax and imports.**
- The measure is parsed as an ordinary expression list (`plugin/standard/termination/TerminationPlugin.scala:50-51`). [read]
- `beforeResolve` then turns a call whose name is a predicate into a predicate instance (`:80-84`). It does this both for `P(n)` and for `acc(P(n) [, perm])`, and the permission is thrown away: [read]
  `case pc@PCall(idnUse, args, None) if input.predicates.exists(_.idndef.name == idnUse.name) => PPredicateInstance(PReserved.implied(PMarkerSymbol), ...)`
- The imports are added automatically in `beforeTranslate` (`:182-193`). For each type, the import is added only if a domain named `<Type>WellFoundedOrder` is not already in the program: [read]
  - `Int` gets `decreases/int.vpr`.
  - `Ref`, `Bool`, `Perm`, `Multiset`, `Seq` and `Set` get their own file.
  - Any other type gets only `declaration.vpr`.
  - A predicate instance gets `predicate_instance.vpr`:
  `val predImport = if (usesPredicate && !presentDomains.contains(s"PredicateInstances${WellFoundedOrderDomainName}")) Some("import <decreases/predicate_instance.vpr>") else None`
- `predicate_instance.vpr` itself imports `predicate_instance_nested.vpr` and `predicateinstance/pi.vpr`. Only the domains of these files are merged into the program (`:196`). That is where `decreasing ⇔ nestedPredicates`, the always-true `bounded`, and the `nestedPredicates` axioms for transitivity and irreflexivity come from. [read]
- So today's integer `decreases n` also gets `int.vpr` automatically. A silver test uses `decreases list(xs)` with only `import <decreases/multiset.vpr>` and expects it to pass (`src/test/resources/termination/functions/basic/allTypes.vpr:4,144-149`). [read]
- cerastes passes Silicon no plugin flags (`src/driver/silicon.cpp:133-143`), so the default plugins Termination and then PredicateInstance run in that order (`frontend/SilFrontend.scala:127-132`; folded in order at `plugin/SilverPluginManager.scala:54-55`). [read]

**(b) Where the nested fact comes from, and `wildcard`.**
- The function's proof method is built from its body. `ExpTransformer.scala:60-72` rewrites `unfolding acc in body` into `if (b) { permCheck; unfold acc; <checks of body>; inhale false }`. [read]
- When the function's own measure contains a predicate instance (`requireNestedInfo`, `FunctionCheck.scala:46,58-60`; `NestedPredicates.scala:30-32`), the rewrite `addNestedPredicateInformation` (`NestedPredicates.scala:34-37`) replaces each `Unfold` with: `varP := PI(P(args)); unfold; <transformPredicateBody(body[formals:=args], ...)>`. [read]
- Each `PredicateAccessPredicate` in the body emits `inhale nestedPredicates(varC, varP)` (`:86-104`). [read]
- The permission does not matter:
  - The `unfoldPermission` parameter is only passed down the recursion and never read (`:82-121`). [read]
  - By default every `unfold`/`unfolding` permission in the proof methods is rewritten to `wildcard` anyway (`FunctionCheck.scala:129-132,144-148`; `respectFunctionPrePermAmounts` defaults to false, `frontend/SilFrontEndConfig.scala:149-151`). [read]
- At the recursive call the check is `assert decreasing(PI(P(next)), old(PI(P(n)))) && bounded(old(...))` (`FunctionCheck.scala:232-247`; `DecreasesCheck.scala:129-167`). [read]

**(c) Under an implication: yes.** `case i: Implies => ... If(i.left, Seqn(Seq(thn), Nil)(i.pos), EmptyStmt)` (`NestedPredicates.scala:112-114`), and `&&` is walked on both sides (`:115-118`). The silver test `LinkedLists.sil:9-17` (with an implication and `decreases list(xs)`) has no expected failures. [read]

**(d) Predicate bodies are not checked.**
- The plugin builds proof methods only for functions and only transforms methods (`Trafo.scala:331-334`; `MethodCheck` handles only method calls and loops). [read]
- Its call graph uses only `f.pres ++ f.posts ++ f.body` (`FunctionCheck.scala:317-318`). [read]
- `transformPredicateBody` maps a function application to `EmptyStmt` (`case _ => EmptyStmt`, `:120`). So `pg_nodes_count(next)` inside `P_nodes` produces no check and no call-graph edge. [read]
- Silicon's ordering also ignores predicate bodies by default:
  - `Functions.heights(program, considerUnfoldings = false)` uses `allSubexpressions` (`ast/utility/Functions.scala:27,87-100`). [read]
  - `alternativeFunctionVerificationOrder` defaults to false (`Config.scala:707-712`). [read]
  - With that option on, the result would be the same here, because `P_nodes`'s body only adds a self-edge. [inferred]
- No cycle arises: `pg_nodes_count` has its body's self-edge, and `pg_stack_count` → `pg_nodes_count` gives `pg_nodes_count` the greater height, so it is verified first (`FunctionVerificationUnit.scala:94-97`). [read]
- The application inside the predicate body is a call on a strictly nested instance of a function whose own measure proof covers it, so I see no termination hole. [inferred]

**(e) `pg_stack_count` with an empty `decreases`.** Its strongly connected component is `{pg_stack_count}`, so it takes the non-recursive branch. That branch only asserts the callee's *termination condition* (`FunctionCheck.scala:258-276`). For an unconditional tuple that condition is `TrueLit` (`TerminationASTExtension.scala:133-143`), and `case (_, _: TrueLit) => EmptyStmt` (`DecreasesCheck.scala:50`). So the plugin requires nothing. A callee with no `decreases` at all would give `FalseLit`, which is a termination error. [read]

**(f) Tokens.**
- Write `decreases P_nodes__<id>(n)`. Its leaves are `decreases`, an identifier, `(`, an identifier, and `)`, all already allowed. [read]
- `acc(P(n))` also works but adds nothing. [read]
- The `#` marker is implied: it has no position, and the lint tool skips implied tokens (`scripts/viper_tokens/ViperTokens.java:27-30`; it runs only the plugins' `beforeParse`). [read]
- `import` is never needed. It is permanently refused (`scripts/viper_tokens/allowed.txt:6`; `scripts/test_viper_tokens.py:201-202,558`). [read]
- The lint's *semantic* rules for `pg_` functions must change, but no new token is needed:
  - "one EMPTY `decreases` line and no `ensures`" (`scripts/lint_viper.py:211-212`)
  - "no ... predicate name, application" in the value (`:214`)
  - predicate bodies are also restricted [read]

## 2. The `recunf` arm

- The condition is at `rules/Evaluator.scala:697`: `if (s.cycles(predicate) < Verifier.config.recursivePredicateUnfoldings()) {`. The default for `recursivePredicateUnfoldings` is 1 (`Config.scala:182-187`). [read]
- **Normal arm:**
  - `:713-714`: `val s4 = s3.incCycleCounter(predicate).copy(recordVisited = true)`.
  - It then consumes the instance and records `pa` at the current depth before `changeDepthBy(+1)` (`:726-727`).
  - It produces the body (`:761`, or `:749` when `predContents` is set; that path is off by default because `enableSimplifiedUnfolds` is false, `Config.scala:196-199`).
  - It restores `recordVisited`, applies `depth -1` and `.decCycleCounter` (`:751-756`, `:763-768`), and *only then* evaluates `eIn` (`:758`, `:770`). [read]
- **`recunf` arm (`:781-784`):** [read]
  `val unknownValue = v.decider.appliedFresh("recunf", v.symbolConverter.toSort(eIn.typ), s.relevantQuantifiedVariables.map(_._1))` and `recordFreshSnapshot`; `eIn` is not evaluated.
- **The counter:** `incCycleCounter` and `decCycleCounter` act only when `recordVisited` is true, and `cycles` is `visited.count(_ == m)` (`state/State.scala:141-155`). `recordVisited` defaults to false (`:40`). It is set to true only in three places: [read]
  - while producing an unfolded body (`Evaluator.scala:714`),
  - while consuming a function's precondition (`:625`),
  - while consuming a callee method's precondition (`rules/Executor.scala:560-561`).
- **This program: unreachable.** The only `unfolding`s are at the top of the `pg_` bodies, where `recordVisited` is false, so nothing is counted. No predicate body and no `pg_` precondition contains an `unfolding`. An application only consumes `acc(P_nodes(next), wildcard)`: the callee's body is never evaluated (`:571-690`), and consuming an instance does not unfold it. [read + inferred]
- **Where it is reachable:** an `unfolding P(..)` met while P is already on `visited`. That happens in two situations: [inferred from the code above]
  - P's body itself contains `unfolding P(e) in ...`. Starting from a top-level unfolding, the first nested level is evaluated normally and is counted; the second nested level gets `recunf`. One level more is allowed after a method's `unfold`, which leaves `recordVisited` false.
  - P's body applies a function g whose precondition contains `unfolding P(..)`.
- `unfolding P(n) in unfolding P(next) in ...` in a function body does **not** reach it, because the counter is decremented before `eIn` is evaluated (`:756-758`). [read]
- **Is it sound?** The value is a fresh, unconstrained symbol over the quantified variables only, which loses information rather than adding any. Asserting it would fail, so the effect is incompleteness. The skipped well-definedness is that of a predicate body or precondition, which is checked on its own. Within function axiomatisation the arm can occur only at depth ≥ 1, so the symbol never enters a recorded snapshot or the definitional axiom. [inferred]

## 3. The axiomatisation warning

**What is translated and looked up.**
- The axiom translator translates only `func.body` (`HeapAccessReplacingExpressionTranslator.scala:53`). [read]
- For an unfolding it translates only the `in` part: `case ast.Unfolding(_, eIn) => translate(toSort)(eIn)` (`:145`). [read]
- It looks up each field read (`:144`) and each application (`:169`), keyed by (AST node, context) with structural equality. [read]
- Separately, the predicate triggers (`FunctionData.scala:248-286`) look up the outer unfolding's `P_nodes(n)` (`FunctionEncoding.scala:60-64`). This happens only when there is a recursive call under an unfolding, so it applies to `pg_nodes_count` and not to `pg_stack_count`. [read]
- The warning is printed only when `data.verificationFailures.isEmpty` (`:190`). [read]

**When something is recorded.** Recording happens only at `depth == 0` (`FunctionRecorder.scala:178-184`). [read]

| Expression | Where it is recorded | Depth |
|---|---|---|
| `P_nodes(n)` (the unfolding's instance) | `Evaluator.scala:726`, before the `+1` | 0 [read] |
| Field reads in the predicate body, and its `pg_nodes_count(...)` | produced after `+1` (`:727`) | 1, so not recorded [read] |
| Field read `loc(n,0).v_ptr` in `eIn` | evaluated after `-1` (`:763`); recorded at `rules/HeapSupporter.scala:483-487`, or `:475-477` for quantified fields | 0 [read] |
| The application `pg_nodes_count(loc(n,0).v_ptr)` in `eIn` | `+1` only while its precondition is consumed (`Evaluator.scala:626`), then `s4.functionRecorder.changeDepthBy(-1).recordSnapshot(fapp, ...)` (`:671-672`) | 0 [read] |
| `0 <= result` | translated as `0 <= formalResult`; no heap | n/a [read] |
| `acc(..)` in the precondition | ignored (`:82,97`) | n/a [read] |

- The predicate-body reads are never looked up, because the translator never translates the predicate body. They do not need to be recorded. [read]
- Under the precondition, producing `n != null ==> …` branches, and `?:` branches again. Each of the two `?:` arms is evaluated on one feasible path, so every looked-up expression has a depth-0 entry. [inferred]
- `pg_stack_count`: the field read and the application in `eIn` are both recorded at depth 0, and there is no trigger lookup. [read + inferred]

**My reading:** no warning for either function. I am about 80% confident.

**What could make me wrong:**
- the actual emitted text wraps a body expression in a `let` or quantifier, which changes the context key;
- the solver prunes a branch through some fact of the predicate's pure lines;
- the joiner drops an entry (I read it as merging entries at depth 0, `FunctionRecorder.scala:250-262`).

**What a spike must show:** a Silicon run of the exact emitted file whose output before the verdict contains no `Could not resolve expression` line (and no other `InternalWarningMessage`), with the verdict "verified". It should also include a method that asserts `pg_nodes_count(h) > 0 ==> h != null`, to confirm the definitional axiom was emitted. Today both readers refuse a `pg_` warning (record 0069 item 8, line ~326), so any warning would show up as exit 3.

## 4. Postconditions and limited functions

**The postcondition is assumed at the recursive application.** Confirmed.
- Phase 1 emits `limitedAxiom`, `triggerAxiom` and `postAxiom` before phase 2 verifies the body (`FunctionVerificationUnit.scala:193-199,205`). [read]
- `postAxiom` is `∀ s,args {f%limited(s,args)} let result = f%limited(..) in f%pre(..) ⇒ posts` (`FunctionData.scala:230-242`). [read]
- At the recursive application, Silicon assumes `f%pre` (`Evaluator.scala:657-659`) and builds the unlimited `f(snap, args)` (`:668`). [read]
- `limitedAxiom` (`{f(s,x)} f%limited(s,x) == f(s,x)`, `FunctionData.scala:148-151`) creates the `f%limited` term that triggers `postAxiom`. [read]
- Silicon itself does not check termination; this induction is justified only by the plugin's proof method. [inferred]

**The `limited` mechanism.**
- The definitional axiom is `f%pre ⇒ f(s,args) == body` (`FunctionData.scala:295-309`).
- Its triggers are the unlimited `f(s,args)` and `{f%stateless(args), P%trigger(snapP, args)}` (`FunctionEncoding.scala:66-72`).
- In the body, a same-height (recursive) application is translated to `f%limited` (`HeapAccessReplacingExpressionTranslator.scala:152-158`). So each instantiation unrolls exactly one level. [read]
- A method's application is the unlimited `f` (`Evaluator.scala:668`). So `pg_nodes_count(h) > 0` instantiates the axiom and gives `ite(h == null, 0, 1 + f%limited(…)) > 0`, hence `h != null`, even before any `unfold`. [inferred]
- `unfold`/`fold` in a method assume `P%trigger` (`rules/PredicateSupporter.scala:88-92,214-218,229-233`). Together with `f%stateless` (from `triggerAxiom`) this allows one more unrolling of a limited term. Linking the method's `pg_nodes_count(loc(h,0).v_ptr)` to the axiom's `f%limited(...)` relies on Silicon's snapshot decomposition. [inferred; a spike should confirm `pg_nodes_count(h) == 1 + pg_nodes_count(loc(h,0).v_ptr)` after `unfold`]

**Is the axiom available at `fold`/`unfold` time in methods?** Yes. All functions are verified first, then predicates, then methods. All emitted function axioms are given to the method verifiers before any method runs (`verifier/DefaultMainVerifier.scala:229-272`). [read]
- This holds regardless of predicate dependencies, but only for functions that verified: the definitional axiom is not emitted after a phase-2 failure (`FunctionVerificationUnit.scala:207-213`). [read]
- Inside `pg_nodes_count`'s own verification, its definitional axiom is not yet available; only `postAxiom`/`limitedAxiom` are. [read]

## 5. Permission amounts on predicates

A predicate instance with amount greater than 1 is consistent.
- `PredicateDescription` inherits only `permAtLeastZero` (`resources/ResourceDescriptions.scala:28-30,49-51`). [read]
- `FieldDescription` adds `permAtMostOne`, `permImpliesNonNull` and `permUpperBoundDiseq` (`:53-86`). [read]
- The upper bounds for quantified-permission fields and in mask-heap mode are also field-only (`rules/StateConsolidator.scala:354-394`; `rules/MaskHeapSupporter.scala:121`; `maskHeapMode` is off by default). [read]
- Merging two chunks of the same instance sums the permissions and equates the snapshots (`StateConsolidator.scala:204-208,303-316`). So holding `acc(P(x))` twice gives one chunk with amount 2 and one shared snapshot, and nothing derives `false`. [read]
