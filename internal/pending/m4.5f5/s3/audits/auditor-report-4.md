# Audit CL (M4.5f5 session 3): the lint's Part C rules (SNAP eec3ddba against C1 c252b5c7's scripts)
(saved by the orchestrator from the auditor's hand-back, in substance; mutants and probes in
/tmp/claude-1000/s/204128943183/scratchpad/audit-cl/; about 75 single-edit mutants of the three committed fixtures)

## Verdict
No blocking issue: no hand-written Viper passes the snapshot lint while Silicon verifies something false. Two should-fix
(one rule, one s9 wording), notes. Oracle caveat: the base lint refuses every Part C file, so "pre-existing" is shown on a
pre-Part-C analog (a base list or tree fixture).

## Issues
1. Should fix: a `PL_` predicate on no cycle is admitted (lint_viper.py:5343-5350, node_predicate_problem: nullable, a
   unit, every callee PL_ and declared, no value clause, the table; never that the predicate reaches itself; the base
   required every unit to be of the predicate itself). Mutant m/C2_pl_predicate_off_every_cycle_clean.vpr (node_folders
   + `predicate PL_wrap__9` with the folder's body and its leak rows): snapshot lint 0 problems (with the token check),
   base 51 vs 50; Silicon verifies (unused: nothing false). The lint would not notice a predicate for a structure that
   is not a node, or two predicates for one structure (record 0073 items 1, 3). Fix trialled in a scratch copy: walk
   from the callees with a visited set and require the predicate itself reached: NodeCycleTests + TreeNodeTests 40 OK;
   r2's 118 files 0 problems; 382 c23 base PL_ files 0 problems; two C probes clean; C2 refused.
2. Should fix (the s9 text; soundness: note): admission 2 is wider than "a cycle of two nodes of equal member counts
   with no self-link, swapped consistently in the contracts only": (a) in a body, different counts and a self-link:
   U1 (node_folders.vpr:63-64, the inserted unfold's PL_folder__0(v_f__1) -> PL_item__1) lint clean, Silicon verifies
   (the guard is dead there): the unfold rule (lint_viper.py:5777) reads only the first link's cell, which folder and
   item share; (b) three nodes, a whole method: probe c/p_three.c verifies and lints clean; Q1 swaps PL_a__0 and PL_b__2
   throughout f_a_new__3: lint clean, Silicon verifies (identical bodies, same heap model; the witness says struct_2_a,
   the method hands back PL_b__2(res)); (c) at the declarations self-links do not help (node_shelves B3, B4: 0 problems
   at the predicate lines; refused only by method rules); B2 (counts 2/3) refused by the length check. Every use is
   still checked by Silicon's fold/unfold. A possible tie: the predicate's `// C/C++ predicate` comment name against the
   method's `// cerastes:struct-types` witness.
3. Note (pre-existing; base passes the same on list_rec_dispose.vpr, tree_rec.vpr): measures in a cycle through two
   predicates: an empty decreases, an integer beside an instance in one cycle, a loop measure emptied or integer: lint
   clean, Silicon refuses each run (D1, D4a, D4c, D8c, D8d; D4b not run). Record 0073 item 10's mixed-cycle refusal is
   the reader's.
4. Note (pre-existing; base passes on list_loop_call_null.vpr): the empty-instance block is optional for a node with one
   link into another node (lint_viper.py:5727, len(links) > 1): N1 lint clean, Silicon fails at the held row.
5. Note: admission 3 is narrower than claimed: an in-loop fold on demand over a loaded leaf of the wrong pointee gets
   lint_list_blocks' type refusal (A3b, A3d); not determined: a clean in-loop baseline (no test has the loop).
6. Note: admission 1 holds for requires (S6c lint clean, not run in Silicon); in ensures a dropped unit is refused
   (S6a, S6b, S6d).
7. Note (pre-existing): a unit dropped from a PL_ body is not visible at the declaration (W2, W3); method rules refuse.
8. Note: 382 c23 base files name PL_ (report-2 said 368); same result.
9. Note: the auditor's first harness run wrote scripts/__pycache__/lint_viper.cpython-314.pyc in the auditc worktree
   (gitignored; cleanup).

## Reproduced
The three fixtures and r2's 118 files clean (CLI, token check); NodeCycleTests 18 OK; old vs new over 382 c23 base PL_
files 0 refused, 0 differ; W6a killed; the retired TreeNodeTests case's replacement asserts the same refusal; the table
rule clean on typedef'd links and a three-structure graph. Not run: the full lint suites, the other weakenings,
viper_mutate, run_tests, Silicon on refused mutants and on S6c/D4b, c++20 mutants.
