# mutator-lane report 1 (M4.5e3 session 5)

M = S/mutator-lane. Base: HEAD's tests, frozen m3 binaries, m3-wt's env.sh; Viper = m3-v0's plus Commit 6's tests regenerated with the silicon_timeout hook;
scripts = a copy of HEAD's in M/root/scripts. No tree file changed. No counsel call. No Silicon since the pause (about 21:10Z). No process of mine is left.
No wrong program verified with any emitted Viper as it is.

## Found
1. **Lint false alarm on HEAD (fail-closed; lint-owner's file).** The lint refuses the encoder's unmutated Viper for a binder-free read of element 0
   of a GLOBAL STRUCTURE's member array in the contract of a function with a body: `struct table { int len; int val[4]; }; struct table gt;`
   `pure ge_first(i,a,n) = !(0<=i&&i<n) || a[i] >= a[0]`; `void global(void) REQUIRES(cerastes_reads(gt) && cerastes_forall(ge_first, gt.val, 4)) {}`.
   Message: "`forall` outside decision 0061 item 11: the read `loc(member(loc(GB_gt__0(),0),1),0).v_int` names no bound variable and its receiver is
   none of the admitted ones ... (record 0082 item 11)". File: M/drafts/d_lintfa.c (c23). Clean: the same over `t->val` (formal) and over a global
   `int g[4]` (d_lintfa2.c). A test of this shape would turn check.sh's lint red; a user run is not affected. Not run: Silicon on d_lintfa.
2. No hole found among the mutants judged (below). Three drafts for the older-mechanism gap of session 4's report, outcomes pre-registered.

## Silicon, queue `ten` (the ten new must-fail files of Commit 6): 57 of 285 judged
verified 5, lost 1, new 1 (a dropped fact), passing 25, trivial 15, same 10. **All 10 `same` are dropped ghost facts of f__wf** (a `requires` dropped
cannot make anything verify); no dropped or weakened check row survived among those judged. `post_past`: both post-state framing rows of a member array
(formal and global) make the mutant VERIFY, so session 4's gap 2 is held by that test.
Not judged: 228 (lint: 168 clean, 44 refused, the rest facts). Files not reached at all: loop_alias, two_arrays_loop, behind_application, struct_post.
3 records moved to mut/ten.jsonl.invalid (they rerun): the base of forall_member_unheld_wrong's f_by_parameter__wf was SIGKILLed at 10 s wall under
memory pressure, which the driver prints as "timed out after 900s". It is not a verifier timeout as far as these numbers show.

## Drafts (M/drafts, c23 and c++20 emit; unmutated lint clean; twin line names tests/memory/forall_member_contract.c)
| draft | pre-registered | Silicon (c23) | lint on the drop of each target row |
|---|---|---|---|
| forall_member_wf_overflow_wrong.c | overflow @ L29, L34, L39, L44 | base as pre-registered; each of the 4 row drops loses its error | all 4 CLEAN |
| forall_member_wf_unframed_wrong.c | permission @ L22, L27 | base as pre-registered; drops NOT run | CLEAN |
| pure_member_wf_precondition_wrong.c | precondition @ L25, L30, L36, L40 | NOT run | CLEAN |
Weight of them: the rows are older mechanisms with no member-specific text that I know of, and forall_site_overflow / forall_quotient_overflow hold the
overflow rows over a pointer formal; what these add is the member-array instance. A grep found no must-fail expecting `overflow` at a quantifier over
`p->a` / `s.a`. Land them or not on that basis. "Killed elsewhere" was not searched for the other two.

## Lint prescreen, no prover (lint/<queue>.jsonl; every non-fact mutant, one mutant, whole file)
| queue | what | mutants | lint clean | lint refused |
|---|---|---|---|---|
| ten | above | 258 | 210 | 48 |
| p1 | the drop rows of 13 files of Commits 3, 4 (no exhale) | 117 | 43 | 74 |
| s2 | drop rows of session 2's 8 files (unindexed_wrong whole, leaf_kinds_value, namespace_wrong, neighbours_past, nested_member, post_read_false_alarm, two_leaves_caller, unindexed_sibling_wrong) | 291 | 249 | 42 |
| wk | session 4's weakening sample, all 345 apply to today's Viper | 345 | 209 | 136 |
A lint-clean mutant is a hole only if no must-fail turns red: that needs Silicon, NOT run for p1, s2, wk.

## Owed (all need Silicon), in the order of the briefing
(1) rest of `ten`; then the drafts' remaining drops; (2) facts of the must-verify twins, 67 mutants (specs_facts.txt), none run; (3) p1; (4) s2; (5) wk.
Resume: `. W/build/m4.5e3/s4/m3-wt/build/env.sh; export TMPDIR=S/tmp LANE_RUNS=2; python3 M/driver.py <q> <seconds> $(cat M/specs_<q>.txt)` for
q = ten, facts, p1, s2; `python3 M/driver.py wk <seconds> @M/sample.json`; `python3 M/drun.py forall_member_wf_unframed_wrong pure_member_wf_precondition_wrong`.
The driver skips what mut/*.jsonl holds and runs lint-clean mutants first (lint/<q>.jsonl). Observed: 10 to 25 s wall a run at load about 100.
