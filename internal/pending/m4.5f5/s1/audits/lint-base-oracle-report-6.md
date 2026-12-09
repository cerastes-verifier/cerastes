# lint-owner report 6 (re-read AL-3): the base oracle, a root with a site is no bare instance, four missing cases

Tags: [R] read in code or produced by a command this session; [I] inferred. Nothing is committed.

## OUTCOME: (A) NO REGRESSION against the base lint (acb6ecc1) on any mutant that the base lint can judge; (B) done; (C) done. Tests: `test_lint_viper.py` 1962 tests OK (658 s; `lint-owner-test-full-6.log`); `test_lint_mutate.py` 59 OK; `test_viper_tokens.py` 110 OK (1 skipped) [R]. Broad lint (not the whole directory): 3756 files clean: every c23 file of a6 tests/memory, tests/memory/negative, tests/scalar, the a6 selftest owning_*, pl_*, listp*, treea2_* files and all scripts/testdata/predicates/*.vpr [R]; earlier in this item the 648-file own_*/account*/verifast set was clean too.

## A. The base oracle [R]
Scratch: `git archive acb6ecc1 scripts` extracted to `/tmp/claude-1000/s/334722679420/scratchpad/base` (with `build` and `internal` symlinked to the worktree's), `lint_vpr` of the base module and of the current one, run on the same file (text rules and the position map; the token check's JVM is not part of either verdict). The base lint is not an oracle for any file with a TREE node: it refuses even the clean tree program `S0_base.vpr` (20 problems of the kind "a second nested instance (a tree)"), because trees were not built at acb6ecc1. So for the tree mutants I built the LIST analogues on the base fixture `list_stack.vpr` of acb6ecc1 (its line 135, a `requires` with the site of `p_s` and the unit over its leaf; `LS*`/`LT4*` below), and I read the rest by their verdicts.

| Mutant | Base lint (acb6ecc1) | Current lint | Reading |
|---|---|---|---|
| AL-2 S0_base (clean tree) | refused (trees not built) | passes | not an oracle; correct |
| AL-2 S1 (int cell twice), S2 (site twice), S3 (made-up cell twice): trees | refused (trees not built) | refused | not an oracle |
| list analogue LS1 (the leaf's own cell twice) | refused (core lines counted once) | refused | base already refused |
| list analogue LS2 (the whole site twice before the unit) | refused (token twice: core count) | refused | base already refused |
| list analogue LS3 (a made-up member-7 cell twice) | PASSES | refused | PRE-EXISTING in base (S3's form), closed by `acc_duplicate` |
| AL-2 O0_base (plain site) | passes | passes | clean |
| AL-2 O0_mut (plain site, a cell repeated) | PASSES | refused | PRE-EXISTING in base (plain site has no predicate), closed by `acc_duplicate` |
| AL-3 RD_bare_dup (a bare `acc` twice) | PASSES | refused | PRE-EXISTING, closed by `acc_duplicate` |
| AL-3 R0_base | passes | passes | clean base |
| AL-3 RA1_alias, RA2_arith, RA4_arith2, RA6_cond, RA9_let (the same location spelled another way) | PASS | PASS | PRE-EXISTING, NOT closed: S9 (a deny-list on one spelling) |
| AL-3 RF1_half, RF2_one_over_one_twice, RF3_bare_plus_1_1, RF4_two_thirds_twice (fractions that sum) | PASS | PASS | PRE-EXISTING, not closed: S9 |
| AL-3 RG_guarded, RG2_guarded_true, RL_live_guarded, RT_token_guarded (a repeat under `==>`) | PASS | PASS | PRE-EXISTING, not closed: S9 |
| AL-3 RN_weakmix | PASS | PASS | PRE-EXISTING, not closed: S9 |
| AL-3 T4, T4b, T4_root_instance_after, T4b_root_instance_before, T4c (trees: a root instance beside the same root's site) | refused (trees not built) | refused (the new rule) | not an oracle; was passing in the current lint before this round |
| list analogue LT4 (the root instance `acc(PL_node(p_s), write)` + its guarded liveness AFTER the site and unit), LT4b (BEFORE) | PASS | refused | PRE-EXISTING in base (the audit's issue 1 form), closed by part B |
| list analogue LT4c (between the site and the unit) | refused | refused | base already refused |
REGRESSIONS (base refuses, current passes) on a form that is not a tree: NONE [R]. The base-passes/current-passes rows are the pre-existing holes for S9: the forms spelled another way, the fractions, the repeats under `==>`.

## B. AL-3 issue 1: a root with a block site is no bare instance in the same list (`lint_predicates`, the contract loop)
A root R has a site in the list when a top-level conjunct is its token `acc(loc(block_of(R), -1).tok)` or its unguarded liveness cell `acc(lvloc(block_of(R)).lv)`; a bare-name instance `acc(PL(R), write)` of the same R in the same list is refused: "the instance `PL(R)` stands beside the block site of `R` ... the list would hold it twice (record 0073 item 4)". Both directions (a root that has an admitted segment: it has the site's token; an instance whose root has any site conjunct) are one text test. Cases (`TreeNodeTests.test_a_root_with_a_site_is_no_bare_instance_in_the_same_list`): T4 (instance after), T4b (before), between the site and the units, beside the token only, beside the liveness cell only, and the list form (after, before, the site alone) [R]. The a6 regeneration: no false alarm.

## C. The four missing cases (`test_the_duplicate_rule_reads_bodiless_methods_two_lines_inhale_and_wf_methods`)
TW6 a bodiless method's contract (`f_malloc__4`, one `ensures` with the conjunct twice); TW8 the same conjunct on two `requires` lines of one method with a body; TW9 a `__wf` method's `requires` (the contract rule reads `__wf` methods: the exclusion in report 5 §1 was for the body statements only); TW5 an `inhale` statement. Each weakening is caught [R]: skipping bodiless methods, skipping `__wf`, reading `exhale` only, reading each line alone, ignoring the site's token (B2), ignoring the site's liveness cell (B3), dropping the whole rule (B1).

## D. `acc_duplicate`, named for what it is
Its docstring and this report: a DENY-LIST on one spelling (a top-level bare `acc(L)`/`acc(L, write)`, compared by the text of `L`), NOT a closure of the hole. Not seen: the same location spelled another way (alias, arithmetic, `let`, conditional), fractions that sum to a whole, a repeat under `==>` or a quantifier, a repeat across statements, and a repeat inside a guard of a trusted contract (the `==>` shape of `malloc`'s second `ensures`). Issue 2 (the closure) is S9's; the check on the Silicon side is `viper_mutate.py` on the must-fail tests.
