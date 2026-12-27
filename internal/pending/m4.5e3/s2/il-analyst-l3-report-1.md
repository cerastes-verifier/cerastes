# il-analyst-l3 report 1: Audit T's should-fix (question 1979) and Audit TL's B1 (M4.5e3 session 2)

Only src/vir/lower.cpp changed. No commit, no counsel call, nothing unsound found.
Diff of this step: /home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.5e3/build/m4.5e3/s2/il-analyst-l3/lower.cpp.diff (against the file as it stood when I took it; copy lower.cpp.before; lower.cpp.step1 = after step 1).

## Step 1: two framing branches removed
- fq_struct_after removed (old 16406-16420; no other caller).
- fq_leaf_cell (now 17322-17336): the cell is the read's leaf only where rst == st and the whole member path == the leaf path; test on `base`.
- fq_leaf_site (17337 on): the site_has_arrays loop over site_arrays removed. fq_leaf_block (17385) unchanged in code; same narrower test through fq_leaf_cell.
- Comments say what is framed; a cell inside another structure and an array part of structures give no disjunct (false alarm at most).

## Step 2 (coordinator's addition, Audit TL B1): a row's own leaf first
- forall_expr, hunks at 16865-16900: for a row with an own_leaf, its sets (all states) first, then the other leaves its text reads, in class order.
  Rows over several leaves, the clause's product sets, and classes with empty paths are untouched.

## Proofs
- -Werror build rc 0; format.sh --check: 177 files conform.
- Self-test (final): 5743 / 1811, 0 problems; the base's 11382 files: 0 differ (104 new files).
- After step 1 alone: self-test files identical to f1's (11486), and the 48 .vpr + 48 maps of the 29 forall_struct* tests and examples identical: NO file differs by a dropped disjunct.
- After step 2: every difference is the ORDER of trigger sets only (classify.py: each differing line equals after sorting each quantifier's sets; 0 other; maps identical).
  Tests and examples, 20 .vpr (each in c23 and c++20): examples forall_struct, forall_struct_error; forall_struct_leaf_apart, _leaf_kinds, _two_leaves;
  negative/ _leaf_apart_shared, _leaf_kinds_value, _member_wrong, _two_leaves_caller, _two_leaves_value.
  Self-test against f1, 21 fqm_*.vpr: alias_leaf, alias_other_leaf_fail, alias_without_equality_fail, bool_pointer_leaves(_fail), call_establishes(_fail),
  cell_keeps_leaf, cell_keeps_no_owned_leaf_fail, eight_sets(_fail), guard_reads_member(_fail), keep_leaf, keep_other_leaf_fail, keep_owned_fail,
  pointer_leaf_ensures_fail, sum_leaves(_fail), two_leaves_use(_fail).  Full list with line counts: /home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.5e3/build/m4.5e3/s2/il-analyst-l3/classify.log
- Silicon (final text, one at a time through memrun): fqm cell_frames_leaf, block_frames_leaf, keep_leaf, cell_keeps_leaf verified; cell_other_leaf_fail (L78),
  block_past_fail (L98), other_type_site_fail (L105) each fail with their one `permission` row.
- Nested step under reads(p->t): NO test and no fqm case has one (fqm_nested_steps uses reads_range).  My probe /home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.5e3/build/m4.5e3/s2/il-analyst-l3/probe/nested_reads.c (p[i].t.x under
  reads(p->t)) verifies, its twin with reads(p->k) fails with `permission`: the path still works.  A test-mutator could take the pair over.
- Not run: run_tests.py, the whole-corpus lint and regeneration, the raw rejection texts.

## For the orchestrator (not my files)
1. THE LINT REFUSES THE NEW TESTS (pre-existing: identical findings on the Viper before my edit): lint_viper over the 29 tests' Viper has 86 findings, all in
   tests/memory/forall_struct_facts.c and negative/forall_struct_facts_wrong.c (both modes), the fact-(d)-over-an-offset-range pair added at 10:04:
   "the test that loc(block_of(p), q0) lies in the range of p does not hold its interval" (K = 1, N = p_n__1-1) and "a shape line ... <= len(block_of(p))".
   The emitted interval is [offset_of(p)+1, offset_of(p)+1+(n-1)), which reads as right; lint-owner's to decide.  lint_viper.py mtime 08:38.  Log: /home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.5e3/build/m4.5e3/s2/il-analyst-l3/lint.log.
   The fqm files lint clean (the one other finding is my scratch directory's missing MANIFEST).
2. internal/encoding.md line 1350-1351 ("or an array part of such elements frames a leaf read") is stale after step 1; also no word on a shorter member path.
   edg-backend's file.
