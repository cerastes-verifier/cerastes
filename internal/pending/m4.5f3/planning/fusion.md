# Fusion survey (Lee, Klose, Lee, Müller, Oh, SPLASH Companion 2026)

Nothing from the artifact was run (no Docker, sbt, java, Silicon or Python from it). I read the paper text, read Scala/Python source, and ran `diff`/`grep`. I also unpacked two of the shipped log tarballs (`output/sanitized_experiments/session_*_fusion_20.tar.gz` and `*_baseline_20.tar.gz`) into scratch, read only their `run.log` and `task_summary.json` files, and ran a parsing script I wrote on those. Paths below are relative to the artifact root (`fusion/`). The paper is 6 pages, so it is thin; most of the detail is in the code.

## 1. Method

**Loop.** [read: paper §2, p.92-93] A worklist search over annotated versions of one target function:
1. Pop a version and run the verifier.
2. If it verifies, return it.
3. Otherwise extract failure-local information: the failure location, the missing access, the symbolic-heap resources, and the concrete receiver and argument expressions.
4. Map the available resources and the missing access onto graph nodes, search the graph, and turn each path into a candidate `fold`/`unfold` sequence.
5. Instantiate the sequence with the concrete expressions, insert it "immediately before the reported failure location" in a fresh copy of the source, and push the copy on the worklist.

The search repeats until a version verifies or the attempt budget runs out.

**Where the loop lives.**
- [read: `src/fusion_gobra.py:1-12`, `:1432-1600`] A Python script runs a FIFO BFS (`deque`).
- Children are deduplicated by a hash of the whole source text (`seen`).
- Each attempt writes the candidate source file and launches a full Gobra run with `--tryFold`.
- Gobra is a candidate generator for one failure only. [read: `gobra/src/main/scala/viper/gobra/tryfold/TryFoldWorklistEngine.scala:61-100`] `verify` runs once, exports JSON, and returns the original errors.
- There is no state-level search inside the JVM and no incremental verification. Each candidate is a fresh JVM run of Gobra on the file. [inferred] Per-attempt cost is therefore high, roughly 50 s from the logs.

**Trigger.**
- [read: `gobra/src/main/scala/viper/gobra/tryfold/TryFoldFailureContextExtractor.scala:30-40, 108-118`] Synthesis looks at only the first error, `failure.errors.headOption`.
- The target node is derived from an `InsufficientPermission` reason, or else from the extracted target-permission entries.
- Other failure kinds produce no target and so no candidates. Example: `failure_endpoints_unavailable`, 3 cases in the shipped fusion_20 run.
- The paper says "verification failure due to a missing resource" (abstract). That matches the code.

**Predicate dependency graph.**
- [read: `gobra/src/main/scala/viper/gobra/tryfold/PredicateDependencyGraphBuilder.scala:1-140`, `PredicateDependencyGraph.scala`] Nodes are `PredicateNode(name)`, `FieldNode(name)` and `BoolLiteralNode`.
- An edge `P -> R` is added for every predicate access or field access (including field-access predicates) found anywhere in `P`'s body.
- Each edge keeps "callsite templates": the owner's formal parameters and the callee argument expressions. These are used later to instantiate arguments.
- Pure conditions are dropped, so the graph over-approximates [read: paper §3.2, p.94]. The one exception is `CondExp` branches on the receiver's dynamic type, which become labelled "dynamic alternative" edges. These serve Gobra's interface predicate families.
- The graph is at definition level: predicate name and field name, not instances.
- [read: paper §3.2, p.94] There is no per-edge guard such as `x != nil`, so for a null-guarded recursive predicate the edges are unconditional.

**Pathfinding.**
- [read: `gobra/src/main/scala/viper/gobra/tryfold/TryFoldPathExplorer.scala:38-100`] A BFS from all source nodes (the node kinds of the heap chunks present, plus `true` literals) to the single target node.
- Edges are taken forward as `unfold p` and backward as `fold p`. [read: paper §3.3, p.94]
- An immediate backtrack is forbidden. The default max depth is 3 steps [read: `gobra/src/main/scala/viper/gobra/frontend/Config.scala:89`; the script passes `--path-max-depth 3`, `src/fusion_gobra.py:155-159`].
- Recursion is bounded only by that depth. The paper says "Fusion bounds the maximum path length" [read: paper §3.3, p.94].
- A path may mix folds and unfolds. Moves are ordered unfold before fold, then by predicate name and node id.
- Paths are deduplicated and sorted by (length, ids).

**Candidate generation and ranking.**
- [read: `TryFoldDynamicAlternativeFilter.scala`] A filter drops paths whose required dynamic-type alternative contradicts the type facts resolved at the failure.
- [read: `TryFoldAnnotationCandidateBuilder.scala`, 909 lines] "Materialization" propagates concrete argument expressions along the path using the call-site templates, and infers a permission amount for each step, including wildcard permissions. At most 5 concrete sequences per path are kept (`DefaultTryFoldMaxConcreteCandidatesPerPath = 5`). Paths that cannot be instantiated are logged as "drops".
- [read: `TryFoldWorklistEngine.scala:200-240`] Sequences are deduplicated and sorted by (number of steps, signature string), and at most 64 children are taken (`DefaultTryFoldMaxChildrenPerFailure = 64`, `Config.scala:87`).
- There is no cost model or scoring. The ranking is shorter sequences first plus the BFS order, and the verifier alone validates.

**Insertion location.**
- [read: `TryFoldInsertionPlanner.scala:55-120`] For ordinary failures the anchor is the error position.
- For `PostconditionViolated`, the anchor is the last return marker found in the failing state's old-heap labels. A Gobra-side pass, `TryFoldReturnMarkerInstrumentation`, plants labels at returns.
- For postcondition failures all `fold`s are rewritten to `defer fold` (reverse order) after the `unfold`s.
- This is one anchor per failure, with no earlier-point or inside-a-conditional placement. The paper names this as a failure cause [read: paper §4.2, p.95].

**Predicate arguments.** Handled by the call-site templates and unification (`deriveArguments`, `unifyExpPattern`, `TryFoldAnnotationCandidateBuilder.scala:378-490`), with expression normalization (`TryFoldExpNormalizer.scala`) and alias resolution (`TryFoldAliasResolver.scala`). Expressions are mapped back to source names through the symbolic store, and candidates whose expressions cannot be named in scope are dropped (backtranslator, `TryFoldGobraAnnotationBacktranslator.scala:2563`).

**Quantified permissions.**
- [read: `gobra/src/main/scala/viper/gobra/backend/TryFoldSourcePermissionExtractor.scala:105-160`] Silicon `QuantifiedFieldChunk` and `QuantifiedPredicateChunk` are read as available resources, via singleton arguments only.
- The Figure 2/3 example (the `Bytes` predicate with `forall i :: acc(&h[i])`) works at node level without reasoning about the quantifier [read: paper §3, Figs. 3-4].

**Out of scope or unhandled.**
- Magic wands: no handling in the tryfold code. The only mention of wands is return-marker instrumentation that walks into `PackageWand` blocks (`TryFoldReturnMarkerInstrumentation.scala:152, 199`).
- `unfolding` expressions: never synthesized. Only statements `fold`/`unfold`/`defer fold` are output. [inferred] Benchmark stripping removes only whole-line `fold`/`unfold`/`defer fold` annotations (`src/fusion_gobra.py:622-624`), so `unfolding ... in` expressions stay in the source.
- Loop invariants and pure conditions are not synthesized. [read: paper §2] The input is a function "with functional specifications and other proof annotations already written".
- Only the first error is repaired per iteration.

## 2. Evaluation

**Benchmark.** [read: paper §4, p.94]
- 149 VerifiedSCION functions (135.1 kLoC project) that originally had at least one fold/unfold and that verified with the original annotations. They average 4.28 fold/unfold lines each.
- Selection is by a `// FOLDBENCH` marker in the source (`src/fusion_gobra.py:32, 541`).
- [read: `README.md`, "Reproducing"] 149 targets in 19 files and 10 packages.
- Per function, all whole-line fold/unfold annotations are removed and Fusion must re-synthesize them.
- Enum is a one-step enumerative baseline: one `unfold` of any predicate chunk in the heap, or one `fold` of the failing target [read: `TryFoldEnumerativeBaselineCandidateBuilder.scala`].

**Results.**

| Item | Paper | Shipped logs |
|---|---|---|
| Fusion solved | 93/149 (62.4%) [paper §4.1, p.95] | 92 solved; 91 within 20 min (`README.md` states 91/149, 61.1%) |
| Enum solved | 73/149 (49.0%) [paper §4.1, p.95] | 70/149 (`README.md` states 70/149, 47.0%) |
| Mean time | 3.3 min end to end, 1.5 s graph search [paper §4.1, p.95] | 203 s mean, 156 s median, max 1244 s (my parse of the shipped log) |

[read: the shipped logs, `output/sanitized_experiments/session_20260624_120233_fusion_20.tar.gz`] The logs are a different run from the paper's, with a one-to-three function difference. The README's numbers match the logs, not the paper. A runtime difference of this size is not explained anywhere in the artifact.

**What 20 minutes means.**
- [read: `src/fusion_gobra.py:150-196`] The budget enforced by the tool is 20 verification attempts (`--max-attempts 20`), plus a 180 s timeout per attempt.
- [read: `script/reproduce.py:123, 584-590`] The "20 minutes" is a filter at plot time: successes with duration at most 20 min.
- [read: shipped `run.log`] The full run took about 17.6 h wall time for 149 functions.
- So the paper's "20-minute budget" is not a wall-clock cutoff in the artifact.

**Successes.** From the shipped fusion_20 `task_summary.json` files (my parse), the distribution of `success_attempt` over the 92 successes is:

| Attempt | Count |
|---|---|
| 1 | 6 |
| 2 | 18 |
| 3 | 25 |
| 4 | 17 |
| 5 | 13 |
| 6 | 5 |
| 12 | 3 |
| 11 | 2 |
| 8, 9, 20 | 1 each |

- The median is attempt 3 (mean about 4.1).
- Six functions verify at attempt 1, i.e. with the removed folds/unfolds not needed, so they need no synthesis. [inferred] The honest number needing synthesis is about 86 of 149.

**Failures.** 57 failures in the shipped run. Cause of the last attempt, from `candidate_generation_summary.cause`:

| Cause | Count |
|---|---|
| Budget exhausted (20 attempts) with candidates still available | 32 |
| Budget exhausted with a timeout on the last attempt | 2 |
| Candidates produced but all dropped by back-translation or filtering | 11 |
| No graph paths | 4 |
| Failure endpoints unavailable (not an `InsufficientPermission`-style failure) | 3 |
| Candidate caused a parse or type error | 2 |
| Verification failed before path export | 2 |
| Materialization failed | 1 |

The paper's two causes are the over-approximating graph and the single insertion point [read: paper §4.2, p.95].

**Verifier calls.** One Gobra invocation per attempt, at most 20 per function. 34 of 57 failures used all 20.

**Determinism and stability.**
- [read: code] The generation pipeline is deterministic by construction: sorted ids, `LinkedHashMap`, signature dedup, FIFO BFS.
- Nothing in the paper or artifact reports repeat runs or a variance measurement.
- The result depends on Z3 and the 180 s timeout. Silicon and Z3 timing noise could change which attempt succeeds. [inferred]
- There are fusion_10/fusion_20 and baseline_10/baseline_20 archives. These vary the attempt budget, not the seed, so they are not a repeatability test.
- Synthesized annotations are not canonical. The first sequence that verifies in BFS order wins. [inferred] No evidence compares them to the human-written ones.

## 3. Engineering

**Languages and layout.**
- [read: `README.md`] FUSION is "implemented as a Gobra-based tool". Gobra is Scala, and the Fusion-specific code is 17 Scala files under `gobra/src/main/scala/viper/gobra/tryfold/` plus `gobra/src/main/scala/viper/gobra/backend/TryFoldSourcePermissionExtractor.scala`, about 7,900 lines in all.
- The largest file is `TryFoldGobraAnnotationBacktranslator.scala` at 2,659 lines, which turns Viper expressions into Gobra source text.
- The orchestration is `src/fusion_gobra.py`, 1,888 lines of Python.
- Config JSON is in `src/config/`, and there are tests in `gobra/src/test/scala/viper/gobra/tryfold/`.
- Hooks in Gobra: `gobra/src/main/scala/viper/gobra/backend/ViperBackends.scala:79-83` adds `--tryFold --enableDebugging --disableInteractiveDebugging` to the Silicon options. `gobra/src/main/scala/viper/gobra/backend/BackendVerifier.scala:134-190` extracts Silicon's `SiliconDebuggingFailureContext` (store, heap chunks, old heaps, branch conditions, failed assertion) into JSON.

**How it talks to the verifier.**
- [read: `README.md`] It uses Gobra as a subprocess: `java -jar gobra/target/scala-2.13/gobra.jar -i __TARGET__ ...` (`src/config/example.fusion.config.json`).
- This is neither ViperServer-as-a-service nor raw Silicon CLI.
- The Silicon side is embedded in Gobra's own process.

**Versions.**
- [read: `README.md`, last section] Gobra commit `9a386be`, VerifiedSCION commit `c0b70a6`.
- [read: `gobra/viperserver/silicon/silver/ReleaseNotes.md:1`] The bundled Silver/Silicon ReleaseNotes top is "Release 2025.2" (28/02/25). cerastes's `third_party/silicon` (commit 6b540aa4) tops at "Release 2026.8".
- [read: `dockerfile/Dockerfile`] Ubuntu 22.04, JDK 17, sbt 1.10.0, Python 3.10, system `z3`, .NET SDK 8 with Boogie 3.5.5 (for Carbon, which is bundled but not what Fusion uses).

**Silicon diff.** `diff -rq gobra/viperserver/silicon/src` against `third_party/silicon/src` (cerastes pin, 6b540aa4):
- 63 differing or one-sided files under `src/main/scala` (9 of them one-sided; 9,693 diff lines in `src/main/scala`) and 15 under `src/main/resources`. The `silver` submodule has 23 more differing files under `silver/src/main`.
- These are almost entirely version drift. cerastes is newer: `enableSimplifiedUnfolds`, the `maskHeapMode` heap encoding with its new `heapwrappers_*`, `mask_*` and `maps_*` resource files, and a `sif` plugin in silver.
- The bundled Silicon has exactly one Fusion-specific hunk that I found: a no-op option `val tryFold` ("Enable tryFold mode", `gobra/viperserver/silicon/src/main/scala/Config.scala:824-828`). It is not read anywhere else in Silicon (grep of `tryFold` over `gobra/viperserver` hits only that definition).
- So Fusion does not need a modified Silicon. It needs Silicon's existing `--enableDebugging` mode and the `SiliconDebuggingFailureContext.state` field. The case-class lines are identical in both versions (`src/main/scala/interfaces/Verification.scala:138-150`).
- I cannot say from a diff against a different version whether the bundled Silicon has other local patches. [inferred] I found none.
- Porting to cerastes's Silicon has one catch. [read: `third_party/silicon/src/main/scala/Config.scala:796-799`] cerastes's Silicon rejects `--enableDebugging` together with `--maskHeapMode`. The chunk classes that Fusion's extractor reads (`GeneralChunk`, `QuantifiedFieldChunk`, `QuantifiedPredicateChunk`) may also differ in the newer Silicon. [inferred] Unverified.

**Licences.** [read: `LICENSE`-type files]
- Gobra (`gobra/LICENSE`) and ViperServer (`gobra/viperserver/LICENSE`): MPL-2.0, with exceptions (not read in full).
- Silicon and Silver (`gobra/viperserver/silicon/LICENSE.txt`, `.../silver/LICENSE.txt`): MPL-2.0.
- Benchmark: VerifiedSCION sources carry their own licences (for example `benchmark/verifiedscion/pkg/scrypto/cms/LICENSE`). I did not read them.
- Fusion's own files (the `tryfold` package and `src/fusion_gobra.py`): no licence header, and there is no top-level LICENSE file in the artifact root. The paper is CC BY 4.0. [inferred] The reuse terms of the Fusion code are therefore unclear from this artifact alone. Check the GitHub repository (`kupl/Fusion`, named in the paper) before copying code.

## 4. Level of operation

- Fusion works on Gobra programs and writes Gobra source. [read: paper §2, p.93] "Although source-level annotation generation is currently implemented only for Gobra, Fusion can be easily extended to other front-ends by adding a source-level translation layer."
- Graph building and path search run on the translated Viper program (`vpr.Program`, `PredicateDependencyGraphBuilder.build`). The failing state comes from Silicon.
- [read: `TryFoldWorklistEngine.scala:61-71`] The entry point takes Gobra's internal program (`in.Program`) and relies on metadata that only Gobra's translator provides (`TryFoldTranslationMetadata`, dynamic predicate families, return markers).
- The candidate is rendered into Gobra surface syntax, and the check is a full Gobra re-run on the source. The back-translator is the largest file.
- Mapping synthesized Viper annotations back to Gobra is the heaviest engineering part. [inferred]
- The CLI takes only a Gobra command template: `__TARGET__` after `-i` (`README.md`, "Config file format"). There is no `.vpr` input mode.
- Could it be pointed at any Viper file? Not as shipped. [inferred] The graph and path-search core is independent of Gobra, as the `PredicateDependencyGraph` code takes only `vpr.Program`. Using it on another front end's Viper needs: a failure-state extractor (reusable), an expression-to-source map (not reusable), and a source-patch step. For a `.vpr` file the source patch could be done directly on Viper text, since Viper `fold`/`unfold` are native statements. For cerastes, where the front end owns the C++ source and the emitted Viper is generated, the natural place for a Viper-level patch is the Viper emitter itself.

## 5. Gobra itself

**Automatic folds/unfolds in the encoder.** I found none.
- [read: `gobra/src/main/scala/viper/gobra/translator/encodings/defaults/DefaultPredicateEncoding.scala:109-133`] Viper `Fold`, `Unfold` and `Unfolding` are produced only from the user's `in.Fold`, `in.Unfold` and `in.Unfolding`.
- [read: `gobra/src/main/scala/viper/gobra/translator/encodings/preds/PredEncoding.scala:120-180`] Predicate-expression `PredExprFold`/`PredExprUnfold` are also user-written: they unfold or fold the constructed predicate and inhale or exhale the glue facts for function-valued predicates (closure-like predicates).
- A grep of `translator/` for `vpr.Fold`, `vpr.Unfold`, `Fold(` and `Unfold(` finds only these two encodings plus a pass-through in `SIFLowGuardTransformer.scala:401-427` (security-information-flow transformer, which re-encodes the user's statements).
- [inferred] Structs, pointers, arrays and slices are encoded as Viper fields or quantified permissions, not predicates, so they need no fold. Interface and closure predicates (`mem()`) are user-defined and user-folded. The `translator/encodings/` directory holds these encodings, and none inserts a fold or unfold.
- The user's fold/unfold annotations in VerifiedSCION are the whole thing: 994 lines in 199 of 361 annotated functions [read: `README.md`, "Expected Output"].

**User syntax.** [read: `gobra/docs/tutorial.md:367-401`]
- Statements `unfold list(ptr)` and `fold list(ptr)`, and with permissions `unfold acc(list(ptr), p)`.
- Expression `unfolding list(ptr) in ptr.value` (also `unfolding acc(list(ptr), _) in ...`), for pure functions and specifications where statements are not allowed.
- `defer fold` is also used.
- The benchmark uses `//@ unfold acc(h.Mem(), R13)` style (for example `benchmark/verifiedscion/pkg/addr/host.go:207-222`).
- The tutorial explains that Viper is isorecursive; the user writes fold/unfold at every transition [read: `gobra/docs/tutorial.md:367-373`].

**Magic wands.** Supported. [read: `gobra/src/main/scala/viper/gobra/ast/frontend/Ast.scala:992-1074`] AST nodes `PMagicWand`, `PPackageWand` (with an optional proof script) and `PApplyWand`. [read: `translator/encodings/typeless/AssertionEncoding.scala:80-111`] The encoding is to `vpr.MagicWand`, `PackageWand` and `ApplyWand`. VerifiedSCION uses them: `benchmark/verifiedscion/router/dataplane.go:1079` has `apply acc(result.OutAddr.Mem(), R15) --* acc(sl.Bytes(tmpBuf, 0, len(tmpBuf)), R15)`. Fusion does not synthesize them.

## 6. For cerastes [inferred throughout]

**Cost.**
- The fixed, one-node rules cost nothing at verify time. Fusion's search needs about 1 to 20 full verifier runs per failing fold site.
- Per-attempt cost is high because each attempt starts a fresh JVM Gobra and re-verifies the function. The shipped logs average 3.4 min per solved function, the mean time per attempt about 50 s (my estimate from log timestamps), and 203 s mean over the 92 solved.
- For cerastes, that cost sits in `check.sh`, on every golden test that would need a deeper fold, and in the user's loop. It is not acceptable inside `verify` itself as a default.

**Determinism and golden tests.**
- The pipeline is deterministic by construction, but the outcome depends on Z3 and Silicon timeouts, and the "first verifying sequence in BFS order" can change if the prover is upgraded or the machine is loaded.
- Golden tests that compare emitted Viper byte for byte need a stable emission. A searched fold is a function of prover behaviour, so a Silicon or Z3 pin change would change goldens or reveal timeouts.
- Search-and-validate therefore cannot sit in the emission path unless the result is cached or frozen into the source or a sidecar file that the user commits. Invariant 4 (no inhale/assume) is not affected, since folds and unfolds are not assumptions.

**Failure modes of search.**
- A budget miss looks like a verification failure, so the user sees a bogus error with no hint that the annotation was just not found. Fusion's own failure causes (§2) are: 32 of 57 simply ran out of attempts with candidates unexplored, and 11 produced candidates that the back-translator dropped.
- The single insertion point cannot place a fold earlier than the failing statement or inside a branch.
- Soundness is not at risk: Silicon validates every candidate, and folds and unfolds are sound steps.

**Could the graph idea become a fixed rule?**
- For the structures cerastes synthesizes, the graph is trivially derivable from the predicate definitions the encoder already writes: `list -> field next, list` (self-edge, null-guarded), and for trees `tree -> left:tree, right:tree`, and mutual ownership `A -> B -> A`. The rule that falls out of Fusion's search is "to establish `P(x)` from the fields of `x`, fold bottom-up along the reverse edges, from the deepest owned child that is already folded". Likewise, "to read a field of `x.next`, unfold `x` then `x.next`".
- The two things Fusion cannot do are what cerastes needs for depth: a self-edge makes the path unbounded (Fusion cuts at depth 3), and the graph forgets the null guard. A fixed rule is better placed to use the guard. For a recursive node it can use the loop or recursion structure instead of path search, and it should stop at the nodes the C code dereferenced, not at a depth.
- [read: paper §3.2] The graph is a conservative over-approximation: dropping the guard is the very imprecision that makes Fusion try infeasible sequences. cerastes knows the guards, so a rule can be exact where Fusion must search.
- A depth-3 limit in Fusion roughly matches "one node deep" in cerastes, so Fusion's depth data (most successes need 2-5 attempts, i.e. short sequences, p.95) supports the idea that short fixed sequences cover the common cases. The paper's own explanation (p.95): "many missing annotations can be synthesized as short local sequences".

**Recommendation.** [inferred]
- Design reference: yes. Offline tool: plausible. Component of `verify`: no.
- As a design reference, the useful ideas are the edge-direction convention (forward = unfold, reverse = fold), the "available chunk to missing access" framing, the `defer fold` rewrite for postcondition failures, and the failure-state fields of `SiliconDebuggingFailureContext`.
- As an offline tool, a dev-time helper could run a Fusion-style search on a failing golden test and print a candidate fold for the author to commit. It would use the existing `--enableDebugging` path, but cerastes's Silicon rejects it with `--maskHeapMode` (§3), and the extractor targets the older chunk classes.
- As a component, no, because of the cost, the dependence on Gobra's translator metadata (so it cannot be pointed at a cerastes `.vpr` as shipped), and the golden-test and determinism concerns above.
- If the owner wants evidence before deciding, one cheap check is to take cerastes's one-node rule and compare it with the first Fusion-style sequence on a handful of tree and mutual-ownership tests, once those exist. That is a design experiment, not a build.
