# M4.5f5 planning: Silicon and silver facts, the pins and page sentences, consumer candidates (2026-12-08)

Verbatim report of a read-only survey agent (Explore, no advisor) at `0d857c71`. Part 1: the termination plugin on
methods, two nested instances, mutual predicates, null instances, costs (KNOWN: a recorded run or a silver test;
INFERRED: from reading the source; nothing was run at this planning: spike S59 is the test). Part 2: every pin,
self-test case, message and page sentence that names M4.5f5 or that the row changes (the plan's Flips cite it).
Part 3: no owed VeriFast port has a tree or a payload; the lint's list rules. One correction by the cold read: a
third pinned false alarm of two empty lists, `negative/own_list_call_stack_and_node_both_empty.c`, and the lint
fixture `scripts/testdata/predicates/list_pair.vpr` belong to Part 2 (the plan's F1 has them).

---

I read only and ran nothing. Answers are tagged KNOWN (a recorded run, a test in the repo, or a silver test) or INFERRED (from reading the source). Abbreviations: T/ = third_party/silicon/silver/src/main/scala/viper/silver/plugin/standard/termination/transformation/ ; ST/ = third_party/silicon/silver/src/test/resources/termination/ ; IMP/ = silver/src/main/resources/import/.

**PART 1: Silicon and Viper**

**a. A method with `decreases P(x)` that recurses on x.next**
- **How the call is checked (read):** Methods get no proof method. Their bodies are rewritten in place (Trafo.scala:33-36). A call to a method in the caller's strongly connected component (call graph at T/MethodCheck.scala:268-287) gets two asserts just before it (:66-106):
  - `assert !old(C) || C'`
  - `assert old(C) ==> lex(calleeTuple[formals:=args], old(callerTuple))` (T/DecreasesCheck.scala:70-97, 111-173).
- **The relation:** for instances it is `decreasing <==> nestedPredicates` and `bounded` is always true (IMP/decreases/predicate_instance.vpr:8-17). So yes, the plugin asserts nested(PI(P(x.next)), old(PI(P(x)))).
- **Where the fact comes from:** once the method's tuple holds an instance, every `unfold` in the body inhales it (MethodCheck.scala:36, 40-41; NestedPredicates.scala:34-71).
- **KNOWN, silver test on a recursive METHOD:**
  - ST/methods/basic/someTypes.vpr:13-23 `predicateTest1`: unfold, then `if (xs.next != null) predicateTest1(xs.next)`, then fold. No expected error.
  - Same file :38-48: the same with a 2/3 fraction.
  - Twins :25-36 and :50-61 recurse on xs after the fold and expect `termination.failed:tuple.false`.
- **KNOWN, silver tests on recursive FUNCTIONS:**
  - ST/functions/existingExamples/LinkedLists.sil:13-59 (length, sum, last, contains, elems, get, ascending; no expected errors).
  - ST/functions/basic/allTypes.vpr:144-149 passes; :151-157 is the expected failure.
  - silver/src/test/resources/sif/termination.vpr:12-17.
- **What cerastes has actually run:**
  - The silver tests write the import themselves. cerastes relies on the automatic import (TerminationPlugin.scala:182). That import is KNOWN to work for a loop (S58 (m), record 0071:287) and for a getter function (S57 b_termination).
  - No cerastes fixture has an instance measure on a METHOD (planning/silicon.md §2; S58 added loops only). So cerastes's own emitted method form is INFERRED.
- **INFERRED preconditions:**
  - old(PI(P(x))) equals the value captured at the unfold only if P(x)'s chunk is untouched between entry and the unfold.
  - PI(P(x.next)) at the call equals the value captured at the unfold only if that chunk is untouched until the call. The value depends on the snapshot (silicon.md §6 item 3).
  - This is KNOWN to bite loops that write a node and fold it back (D5: record 0071:254-257; pin negative/own_list_limit_loop_write_refold.c).

**b. A predicate whose body holds two instances of itself (a tree)**
- **How the body is walked (read, NestedPredicates.scala:82-121, formals replaced by the arguments at :59-61):**
  - a field access gives nothing (:85);
  - a predicate access gives `vC := PI(Q(e)); inhale nestedPredicates(vC, vP)` (:86-104);
  - `?:` becomes if/else (:108-111);
  - `==>` becomes an if (:112-114);
  - every other binary operator, `&&` included, walks both sides in order (:115-118);
  - a unary operator walks its operand (:119);
  - anything else gives nothing (:120: let, function applications).
- **INFERRED:** `x != null ==> (… && acc(P(x.left)) && acc(P(x.right)))` gives two inhales under `if (x != null)`. Per-child guards work too.
- **KNOWN for cerastes's one-instance shape:**
  - Body at tests/viper-smoke/memory/s58_a_null_leaf.vpr:36-38: the nested instance sits inside an `&&` chain under `(p != null) ==>`.
  - s58_m_dispose.vpr verifies with `decreases PL(n)`. That loop's guarded inserted unfolds sit inside an `if` in the loop body.
  - s58_m_never_opens_fail.vpr fails: no nested fact.
- **KNOWN for a tree predicate without a measure:** silver all/third_party/stefan_recent/testTreeRecursive.vpr:17-19 is a two-instance predicate with per-child guards. Its recursive method (:21-50) has no expected errors.
- **KNOWN absence:** no silver termination test has two nested instances.

**c. Mutual recursion between predicates**
- **Read:**
  - Every PI_<P> function returns the one domain type PredicateInstance (PredicateInstancePlugin.scala:65-76; IMP/predicateinstance/pi.vpr:4).
  - nestedPredicates is defined over that type. It is transitive (IMP/decreases/predicate_instance_nested.vpr:10-13, trigger `{nested(l1,l2), nested(l2,l3)}`) and irreflexive (:16-18).
  - The type test in the lexicographic check passes for PA against PB (DecreasesCheck.scala:144-146).
  - `unfold PB(a.b)` is instrumented like every other unfold.
- **INFERRED:** `decreases PA(a)`, unfold PA(a), unfold PB(a.b), then a call on a.b.a passes through transitivity. This needs the two PI_PB(a.b) terms to be the same term, i.e. the same snapshot.
- **INFERRED:** mutually recursive methods share one component, so each call compares callee against `old(caller)`.
- **KNOWN absence:** no silver test of mutual predicates with a measure.
- **Today cerastes refuses predicate cycles:** check_predicate_graph at src/backend/encode.cpp:9711; self-tests predbody_cycle_* at selftest_cases50.inc:155-199.

**d. Method-level checks, and what cerastes emits**
- **Plugin rules (read):**
  - A callee in the component with no tuple (no clause, `_` or `*`): `assert !old(C) || false` (MethodCheck.scala:100-104), which fails.
  - A call outside the component asserts the callee's termination condition (:111-136). That condition is the tuple's condition or true; `_` gives true and no assert (DecreasesCheck.scala:50); no clause or `*` gives false (TerminationASTExtension.scala:133-143), which fails.
  - A caller with no tuple gets no checks at all (MethodCheck.scala:108-109, 138-139).
  - Before a loop in a measured method: `assert !(old(Cm) && cond) || Cloop` (:155-178).
- **KNOWN:** ST/functions/expressions/unfolding.vpr:13-19 (a call into `decreases *` gives `termination.condition.false`); record 0013:17-25 (spike).
- **How cerastes emits recursion:** it does both things.
  - It puts a Viper `decreases` on the method and the plugin checks it (0013 items 4 and 8, lines 52-55 and 76-81).
  - It writes its own explicit row when another fixed point precedes the call (0021 item 4, lines 128-140; lower.cpp:18375-18420). Its `lex_decreases` (lower.cpp:16580-16615) is integer-only: `N_i < M_i && M_i >= 0`.
- **Forms emitted:**

| Where | Form | Source |
|---|---|---|
| Method, bodyless or trusted | `decreases _` | lower.cpp:31108; emit.cpp:443-445 |
| Method, otherwise | `decreases` or `decreases e1, …` | emit.cpp:446-459; lower.cpp:31112-31136 |
| Call's check | "the recursion through this call to `f` may not terminate…" | lower.cpp:17927-17944 |
| Loop | one `decreases …` line | emit.cpp:321-328; lower.cpp:27013-27083 |
| Loop over a list | `decreases PL_<tag>__<id>(v)` | lower.cpp:27015-27040; text at :27078-27081 |
| Getter function | `decreases P(p)` | lower.cpp:32706-32722; emit.cpp:533-544 |

- **Read:** the method measure (31112-31126) and explicit_termination (18384-18398) have no Instance branch. The loop (27015), the getter (32708) and `__wf` (33483-33486) do.

**e. Null instances**
- **KNOWN:**
  - Record 0071 item 8 (:132-142): each fold makes its own null instance. An earlier guard `perm(P(null)) < write` "let one null instance serve two hand-overs at one call" and was removed.
  - own_list_call_two_null_folds.c verifies (two null units at one call) and failed under that earlier guard.
  - own_list_two_null_instances.c verifies.
  - Fixtures: s58_a_null_leaf, _preheld, _nowrite and _nowrite_preheld verify; s58_a_null_leaf_noguard_fail fails at L124; s58_a_null_leaf_two_fail fails at L132. Each fold there has ONE nested instance.
- **The pair row** (strict `a != b`, lower.cpp:10083-10095) is pinned as a false alarm:
  - negative/own_list_pair_two_empty.c: `expect: error permission @ L54`;
  - negative/own_list_limit_loop_two_empty.c: errors at L22 and L28.
- **KNOWN related must-fails:**
  - s58_c_two_instances_fail.vpr: the pair row at L390;
  - s58_c_next_itself_fail.vpr: n->next = n, the nested held row at L360.
- **Read (M4.5f2 silicon.md §5):** an amount above write is consistent, and two chunks of one instance merge by summing.
- **INFERRED, not probed (m4.5f.md:108-111 says the same):**
  - A leaf fold with l == r == null needs 2*write of P(null).
  - With l == r != null, the body needs 2*write of P(l) and, in the list body's shape, the `lv` field twice. Fields are capped at write, so Viper's fold fails.
  - cerastes checks each nested instance's held row separately (`perm(P(link)) >= write`, lower.cpp:10035-10037), and each would pass. So the failure would surface as Viper's own internal error, not a user row.

**f. Costs**
- **M4.5f2:**
  - silicon.md §5: per-session code sizes for f1 and f2.
  - silicon.md §2: the 30 S57 fixtures total 14,584 lines (a_stack 586 lines / 55 KB; d_popn 686 / 64 KB; f_vacuity_fail 1,168 / 97.5 KB).
  - Timings: S56 3-11 s each (il-inventory:9444); S57 4.8-10.1 s each (a_stack 10.0 s, d_popn 9.9 s, e_sum 7.4 s; il-inventory:9551-9580).
- **M4.5f4:**
  - s58_m_dispose 3.8-4.7 s (record 0071:287).
  - s58_a_stack (813 lines / 118 KB) 5.9 s quiet, 12-16 s loaded. Largest file 6.2 s; none over 120 s. Source: build/m4.5f4/s1/il-analyst-report-2.md:11-18 (not committed).
  - Committed emitted Viper: scripts/testdata/predicates/list_*.vpr, 13 files, 3,815 lines, 509 KB.
- **`--exhaleMode=2`, KNOWN:** S58 (e)(ii) ran 408 files (948 runs) with every outcome unchanged and user CPU 1.007x (record 0071:291). S58 (d)'s guard costs within 5%. No known slow case.
- **INFERRED:** each inserted `if` can double the paths (silicon.md §6 item 4).
- **M4.5f4 code sizes (git numstat):**
  - Commit 1a: lower.cpp +136.
  - Commit 1: encode.cpp +581/−12, lower.cpp +401/−61, check.cpp +225, lint_viper.py +414, test_lint_viper.py +350, self-test +391/−64.
  - Commit 2: encode.cpp +301, self-test +434.
  - Commit 3: encode.cpp +288, lint_viper.py +187, test_lint_viper.py +358, self-test +441.

**PART 2: Pins and flips**

**a. Tests naming M4.5f5.** Every `expect:` line carries only a category and a line, never message text. All under tests/memory/negative/:
- own_list_reject_tree.c — `expect: rejected cerastes-unsupported_annotation @ L10` (the second owning member).
- own_list_reject_payload.c — `… @ L9` (the link `next`, not `data`).
- reject_owning_field_mutual.c — `… @ L16` (B's `a`).
- own_list_reject_cycle_by_value.c — `… @ L11`.
- own_list_reject_instance_over_result.c — `… @ L19`.
- own_list_reject_measure_function.c — `… @ L20`.
- own_list_limit_ordinary_loop_loads_head.c — `expect: error lifetime @ L27`.

No doc example names M4.5f5.

**Messages in src/ naming M4.5f5:**
- encode.cpp:35791-35808 (home "M4.5f5"): `"cerastes::owning" on <who> (a second owning member of `S` that points to its own structure (a tree); M4.5f5, record 0071 item 1)`. The payload variant reads "another owning member beside the one that points to its own structure `S` (an owned payload)" (:35795).
- encode.cpp:35821 (mutual cycle) and :35721 (cycle through a by-value member): "... (a cycle of ownership); recursive ownership beyond a list is M4.5f5 (record 0071 item 1)".
- encode.cpp:8435: "`r == NULL || cerastes_owns_block(r)` over a list node is refused: it is over the result (M4.5f5) (record 0071 item 5)".
- encode.cpp:26411: "a block site over a list node in a function's `decreases`: a function's measure over a list is recursion (M4.5f5, record 0071 item 10)".
- check.cpp:539: "... makes the struct own itself (decision 0055 item 2; beyond a list node, record 0071 item 1: M4.5f5)".
- Lint: scripts/lint_viper.py:5848: "... over the result it is M4.5f5".

**b. VIR self-test cases.** None names M4.5f5 in its expected text.
- selftest_cases23.inc:194 `owning_field_cycle_self` (left and right both owning; expects "makes the struct own itself").
- selftest_cases23.inc:203 `owning_field_cycle_pair` (A and B own each other).
- selftest_cases53.inc:48 `listpl_predicate_not_over_a_list_node` (second owning self member `prev`; expects "is not over a list node").
- selftest_cases50.inc:155-199 `predbody_cycle_*` (user predicate cycles).
- selftest_cases55.inc:336 `listpc_measure_is_a_user_predicate`.

**c. Specific pins.**
- loads_head: see (a). Its home is M4.5f5 (deviation D6; handoff Q-1).
- D7, home M8 (not M4.5f5):
  - own_list_reject_loop_site_handover.c `rejected cerastes-unsupported_expression @ L42`;
  - _for.c @ L56; _node.c @ L36; _after_inner.c @ L62.
- Result instance and function measure: own_list_reject_instance_over_result.c @ L19; own_list_reject_measure_function.c @ L20 (`nodes_dispose_rec`).

**d. The fold-on-demand call row.**
- Built at src/vir/lower.cpp:10216-10220 ("calls `f`, which needs the list `x` owns, and folding one node back needs this function"). The rest is appended by block_rows (lower.cpp:9403): " to own the whole allocation `x` points to, without owning it".
- Committed files holding it: 6 lint testdata maps with 65 rows in all:
  - scripts/testdata/predicates/list_bare.vpr.map: 5
  - list_loop_handover.vpr.map: 5
  - list_pair.vpr.map: 30
  - list_stack.vpr.map: 10
  - probes/audit_cl_r08.vpr.map: 5
  - probes/audit_cl_r10.vpr.map: 5
  - Also lower.cpp and three internal notes.
- No test or doc file quotes it. error-messages.adoc:706-718 describes the row without quoting it.
- "53 committed maps" (status.md:62; questions.md:1700-1702) means the regenerated test maps, which are NOT committed. run_tests.py:222 writes them as build/vpr/<test>.<mode>.vpr plus .map. The count came from build/m4.5f4/s3/edg-backend-report-1.md:9: 53 tests, 204 rows.

**e. User pages.**
- memory.adoc:
  - :2389-2393: "only an unguarded `cerastes_owns_block` of a parameter or of the result may cover such a member, and any other owning cycle is rejected".
  - :2594-2599: "*Not supported yet* … a tree (a node with two owning members of its own type), a node with another owning member (an owned payload), structures that own each other, a list over the result … and a function whose measure is a list (a recursion over it): planned, M4.5f5".
  - :2617-2622: a function that takes a list and hands back a new node is refused.
  - :2640-2641: "two nodes open at a hand-over …"; "two empty lists handed over at one call …".
  - :2653-2654: "`lifetime` (planned, M4.5f5)".
  - :2991-2995: "a node with two owning members of its own type (a tree), … two structures that own each other (planned, M4.5f5)".
- annotations.adoc:
  - :538-543: trees, payloads and mutual structures "planned, M4.5f5".
  - `#lists-fold-unfold` at :993-1031: "Deeper than one node, write the step yourself" (:999); the measure is written only on loops; "a list is never one expression of a longer measure" (:1023-1024).
  - :1040: "a second instance … (later)".
- error-messages.adoc:380 (the list measure), :466-474, :706-729.
- verifying.adoc:291-294 (the implied measure applies to loops only).
- tutorial/lists.adoc: "The same stack with owning fields" at :227-294; "What is next" at :296-303 ("a tree (two nested instances) are not supported yet … a tree of owning members, and structures that own each other, are planned").

**PART 3: Consumer candidates**
- **No tree or payload VeriFast example exists anywhere in the worktree.**
  - tests/memory/verifast/ holds: account, address_of_local, call_in_struct_init, carrays, cell, deposit, global_points_to_syntax, globals, globals_heap, globals_struct, issue310, malloc_block, popn, stack, struct_assignment, sum, swap, swap_main.
  - tests/differential/verifast/ holds 6 C++ template tests.
  - The list of owed ports (internal/pending/m4-replan/d-port-sources.md:3-10) has no tree.
  - m4.5f.md:103-104: "None is an owed port."
  - references.md:150-152 cites Gradual C0's BST and AVL benchmarks (a thesis, not VeriFast).
  - The VeriFast checkout is ~/Documents/verifast, branch generic2 (decision 0001:144). It is outside the worktree, so I did not read it. Which examples there are trees or payloads, and their annotations, is still unanswered.
- **Viper models of trees** exist in silver's tests: testTreeRecursive.vpr, wands/examples_paper/tree_delete_min.vpr, src/test/resources/frontends/nagini/…iap_bst.py.vpr.
- **M4.5f4's tests:**
  - Positives: 73, `tests/memory/own_list_<topic>.c` (`expect: verified` plus `native-ok`).
  - Negatives: 213 in `tests/memory/negative/own_list_*` — 66 `own_list_reject_*`, 15 `own_list_limit_*`, 132 error twins.
  - Total 286, plus 31 `tests/viper-smoke/memory/s58_*.vpr`.
- **The lint's list rules (scripts/lint_viper.py):**
  - `lint_list_loops` (:6878; called at :5754): inside a loop it admits a fold or unfold of PL(v) only when the innermost loop holds (PL, v) or its body declares v. It admits a fold on demand over such a bare variable, or in a `return` tail. It admits `decreases PL(v)` only as a while's one `decreases` line over a held unit (LIST_MEASURE_RE at :6842); "a method's measure … stays refused" (:6890-6892).
  - `is_predicate_loop` (:6514): the loop is a predicate loop if its invariant holds a unit, or loop_has_fold, or an inner loop holds a LIST unit.
  - `loop_has_fold` (:6480): true if a fold or unfold statement, or a fold on demand that is not a return's tail, stands inside the loop.
  - `return_tail_reaches_end` (:6845): from that point on there are only asserts, leaf snapshots and fold-on-demand blocks up to `goto l_end`.
- **The call trigger:** m4.5f.md:121-127 says to "add the call trigger to `is_predicate_loop`", i.e. at :6517 beside `loop_units(...) or loop_has_fold(...)`. The reader's counterpart is `stmt_holds_fold` (record 0071 item 8, :143-149).

**Open owner questions** carried in handoff.md §8 (:136-170): Q-1 (the `lifetime` limit, default: build it in M4.5f5), Q-2 (D7), Q-3, Q-4.
