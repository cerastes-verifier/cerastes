# Audit A report (M4.5f5 session 1): trees, Part A
(saved by the orchestrator from the auditor's hand-back, in substance; auditor instance ac6e1382bd302e969, Fable;
probes copied to build/m4.5f5/s1/audit-a-probes/)

Snapshot `50d1df3e` (`.claude/worktrees/m4.5f5-audit`), diff `678cfbe8..50d1df3e -- src tests`. About 30 of 90
minutes. No advisor call. Audit worktree clean; no process left.

## Verdict
**No blocking issue.** No wrong program that verifies, no inhale/assume/axiom added, no infeasible contract or
invariant. One should-fix group (test gaps, invariant 2), one small should-fix (a residue of A1's SF1), notes.

## Answers
- **Q1 (no rule reads one link where a node has two): holds.** Every reader of `pbody.links` in lower.cpp loops
  (`predicate_decl` 9819; `fold_on_demand` 10109, sibling rows 10135; `fold_stmt` 10671, 10725); the value rule keyed
  on the pointee type (5525-5574); leak rows per predicate over every `ensures` instance (22097-22160); the reader's
  closure one instance per owning leaf (encode.cpp 7673-7683, 7790-7809); check.cpp per member (2198-2222,
  1342-1349). The only first-link reader: the inserted unfold's guard (lower.cpp:10582, item 9). Reproduced (C23 and
  C++20): right link dropped under an instance and a site: `leak`; right child freed and left dangling: the right
  link's held row alone; an unowned pointer into `t->right`: the value rule; a three-link node: three sibling rows,
  each sharing pair fails, a dropped third link leaks; links after other members, typedefs, forward declaration, C++
  spelling: both units, sibling row fires.
- **Q2 (sibling and pair rows vs Viper's own fold and exhale): holds.** Reproduced: `left == right != NULL` fails at
  a fold on demand (return), a written fold, a site's closure at a call and at a return, a holder's two leaves;
  `a == b != NULL` fails at a call (two and three instances), a return, a loop's back edge. With one row neutralized
  in the encoder's own Viper: sibling row -> Viper's fold fails; pair row at a call -> precondition fails; at a return
  -> postcondition fails; at a back edge -> invariant not preserved. The callee's contract holds only the units (no
  pair fact assumed).
- **Q3 (the second instance's null fold): holds.** The folded instance is the literal `P(null)` under `if (b ==
  null)` (lower.cpp:10168-10182); the predicate body is one implication from `p != null`; a scan of 9428 regenerated
  files: 180 later-instance null folds each alone in `if (<ptr> == null)`, 2194 link empty-instance folds each under
  0071's guard, 4 other hits = the main fold of a literal NULL argument; without the null fold two empty trees at one
  call fail in Viper's precondition (fail closed); a tree replaced by NULL at a call while kept, or `c = NULL` in a
  loop, is a `leak`.
- **Q4 (vacuity): none found.** 26 `CERASTES_CHECK(0)` markers all reported (site over a tree node each link null
  and not; two instances unknown/both null/both non-null; after calls; after the inserted unfold; inside and after a
  loop with two instances; after receiving a leaf; a three-link node; a holder with two tree leaves; a tree and a list
  in one contract; every branch of a loop with an instance measure). Controls verify (two recursive calls with an
  integer measure; a loop freeing a degenerate tree with `decreases` over the instance). A loop swapping children for
  ever and an empty loop report `termination`.
- **Q5 (list programs keep their Viper): holds, re-run at SNAP's binary.** regen 9428/9428; vprdiff vs base with
  f1-allow: 9310 identical, 32 differences, 32 allowed, 0 unexpected (26 differ, 6 retired tests' entries; 92 new);
  own checker over the 26: only `assert A != B` -> `assert (A == null) || (A != B)` and the three-line null fold;
  each map gains one `fold.failed`/`internal` row per null fold. `rejections.py --base` at SNAP: 3313 runs, 0 changed,
  0 mismatches; removed only `own_list_reject_tree.c`; added only the seven `own_tree_reject_*`. The retired false
  alarms: `own_list_limit_loop_two_empty.c` and `own_list_call_stack_and_node_both_empty.c` now verify;
  `own_list_pair_two_empty.c` loses the pair error and keeps a real `leak` in `main` (why it is replaced, not
  re-expected).
- **Q6 (Audit A1's should-fix items): done as stated, one residue (issue 2).** Self-test at SNAP: 4272 + 980, 0
  problems, identical to a3sf/selftest.

## Issues
1. **Should fix: test gaps (invariant 2); the rows work (probes).** (a) the fold on demand's sibling row
   (lower.cpp:10134-10160) has no C must-fail test (its only must-fail at SNAP, `treea2_shared_subtree`, failed its
   own expectation: sibling row L104 + leak row L111; rewritten after the snapshot, not audited); suggested: probe E2
   (a return) and a call variant. (b) the pair row at a loop's back edge (item 6; lower.cpp:10229-10247 via
   `loop_unit_rows` 31843) has no C must-fail (`own_tree_loop_same_instance.c` is the entry only); suggested: probe
   E11. (c) nice to have: the right subtree dropped (`t->right = NULL`: E4, E5) and the right link's held row alone
   (E7).
2. **Should fix (small): SF1's gate does not stop the dereferences it names.** `internal_error` only records
   (lower.cpp:2822) and lowering goes on (948-957); `fold_on_demand` (10118) and `fold_stmt` (10673) still dereference
   `pl.callee` unchecked; the comment at 9748 overstates. Reachable only in the self-test's raw lowering (check.cpp:1463
   refuses first; the driver returns before lowering, encode.cpp:36509-36525). `nodepl_lower_link_without_a_predicate`
   (selftest_cases56.inc:161) has no function. Fix: null checks at the two sites and an `ru` case with a fold.
3. Note: stale step-A1 texts: encode.cpp:11097-11107 ("built in step A2"; A2 does not build it: question 565, M8);
   encode.cpp:7193-7194; vir.h:995, 1352, 1364-1366; lower.cpp:10670; check.cpp:1640; check.cpp:1320-1331 and 545 still
   say "list predicate", "list node", "one owning member" for a tree.
4. Note: an integer payload beside a link is refused with home "M8" (encode.cpp:35850-35853 via `list_shape_refusal`;
   probe r08); record 0073's "Inside the row" asks for the part's name (Part P); a structure payload names Part P or C
   (35846). F5's pin knows it.
5. Note: a loop's termination text for a tree says "may not get shorter" (lower.cpp:27270).
6. Note: one cause, two diagnostics: a marked or non-node member makes the reader refuse at both owning members.
7. Note: weak needles: `nodepl_lower_list_predicate_link_to_another_predicate`, `nodepl_lower_link_to_another_predicate`
   (selftest_cases56.inc:193, 202) use "which this step does not lower", which the payload arm prints too; "has 1 links
   and 0 payloads" / "has 2 links and 0 payloads" would pin the arm.
8. Note: SNAP's tests against SNAP's binary (C23): 47 of 53 match; the 6 that differ report MORE errors, never fewer
   (own_tree_adopt_left_unheld, _leaf_left_unset, _leaf_right_unset, _member_order_left_unset, _reject_marked_link,
   _reject_node_members); the post-snapshot corrections turn no expected error into `verified`; invariant 1: the only
   existing `expect:` line changed is own_list_leak_beside_two_sites.c's, the only deletions F1's four files.
9. Note: `viper_mutate.py` on the new must-fail tests not yet run (planned after this audit).
10. Note: the reader's unreachable internal errors (encode.cpp:7243-7247, 11097-11108, 35930-35934) have no test.

## Other checks
22 probes of forms Part A must still refuse: all rejected at a C line, exit 2, no internal error (result instance,
function instance measure, `f(t->left)`, tree by value, payload, mixed holder, site hand-over in a loop, global and
`owning` local, marked link, link into another structure, `const` pointee, a user's predicate over or nesting a tree,
a getter over a tree, an instance beside its own site). `--strict-owner` and `--strict-init` treat a tree test as a
list test. No inhale/assume in the diff or the 86 regenerated Viper files of the new tree tests. Four F1 list tests run
as their headers say.

## Not determined
Whether the frozen binaries are built from exactly SNAP's source (sha256 = a3sf/bin; src had no diff vs SNAP when
checked); C++20 runs of SNAP's 53 tests (C23 only; probes both modes); the lint (AL); the rewritten
`treea2_shared_subtree` and the corrected tests (after the snapshot).

## Process note
One cleanup command re-ran the 53-test comparison a second time (four at once) without the runner check first; it
finished and left nothing running. Scratch in /tmp/claude-1000/s/334722679420/scratchpad/audit-a (12 MB).
