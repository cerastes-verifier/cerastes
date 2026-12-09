# Audit AL (M4.5f5 session 1): the lint's tree rules at SNAP 2d5b283b

Paths: LINT = /home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5f5-audit-l/scripts/lint_viper.py (line numbers at SNAP);
scratch = /tmp/claude-1000/s/334722679420/scratchpad/al (nothing written in either worktree; AUDIT_WT `git status` empty at the end).

## Verdict

No soundness hole found: none of my 50 hand-written mutants (a 51st, P5, was malformed by my own edit and shows nothing) passes the snapshot lint and makes Silicon verify what the encoder's own Viper
rejects. Every lint-clean mutant either leaves Silicon's verdict as it was or fails closed in Silicon with another error.

One finding stops the gate, and it is the opposite failure: the snapshot lint REFUSES the encoder's own tree Viper (issue 1).

## Issues

1. BLOCKING FOR THE GATE (fail closed, no soundness loss) - LINT:6112-6131 with `_is_block_site_of` LINT:5496-5518 (refusal at 5515-5517).
   Record 0073 item 4 (a tree node's block site holds one unit per link) is not admitted. I emitted Viper for the snapshot's own 50
   `tests/memory{,/negative}/own_tree_*.c` with the frozen `AUDIT_WT/build/cerastes verify <file> --std=c++20 --keep-vpr` (16 rc 0, 27 rc 1,
   7 rc 2 = 43 .vpr files) and ran the snapshot lint: "61 problems in 43 files", 26 files, ALL one rule: "the unit `PL_tree__0(loc(member(F, k),
   0).v_ptr_struct_0_tree)` over a loaded leaf is `acc(P(L), write)` and its guarded liveness permission right after the conjuncts of the
   block site of its root" (e.g. own_tree_leaf.vpr:40 and :182, own_tree_holder.vpr:40, own_tree_site_touch.vpr 4 times).
   Cause, dissected on own_tree_leaf.vpr:40 (29 conjuncts): site [0..22], unit(left) [23,24], unit(right) [25,26], user's [27,28]. The first
   unit's prefix is a block site (True); the second unit's prefix holds the first unit's `acc(PL(...))` and liveness, so `_is_block_site_of`
   says False; with those two conjuncts taken out it says True.
   Consequence: `check.sh`'s `lint_viper.py build/vpr` cannot be green at SNAP. Report-3's OUTCOME ("the lint admits what lower.cpp now
   emits for a tree") was shown only on the VIR self-test's files, which hold the bare-parameter form `acc(PL(p))`; the a3 regeneration has
   no `own_tree` file. The fix is a new G rule (several units after ONE site: consecutive, in member order, each over a distinct link leaf of
   that site, each with its own liveness conjunct) and wants its own must-fail cases and a look by an auditor: same leaf twice, a unit of
   another root between, units out of member order, the liveness accounting below (LINT:6132 on).
   Output: scratch/lint-c.txt, scratch/c/*.vpr, scratch/cn/*.vpr.

2. SHOULD FIX - LINT:5352-5361 and 5445-5453. The units of a node predicate may stand over leaves of DIFFERENT field types. Mutant P1
   (tree_unit.vpr; member 2's leaf retyped to `v_ptr_struct_1_other` everywhere, the two fields declared; the second unit still
   `PL_tree__0`): lint clean by the CLI (token check included), Silicon "finished verification successfully". The lint checks only the
   pointee's member count (`ptr_lens[key] != qmembers`). Item 2's "each of the predicate itself" means one field type for every unit of a
   Part A node. Consequence: an odd shape only (Ref is untyped; no program of the encoder changes), but `own_link_types` then admits folds
   on demand, contract units and stores over leaves of either type. Statable from the text: all `t` of a `PL_` body are equal (Part C: the
   callee decides the field type, file-wide).

3. SHOULD FIX (the lint or the record) - LINT:5605-5621 (fold on demand), 5705-5719 (written fold); no pair rule anywhere. Record 0073
   item 16 names as lint rules "one liveness row per link, the sibling rows" and "the guarded pair row"; item 6 says "the lint's pair rule"
   lands with the row. The lint identifies only the held rows and the null blocks. Lint clean: sibling row deleted (F7a), over the wrong
   pair (F7b), trivial `x == null || x != null` (F7c), both liveness rows deleted (F7d), link 2's liveness row replaced by link 1's (F7e),
   EVERY block row deleted, leaving null blocks, held rows and the fold (F7f); pair row deleted (N2), trivial (N2b), the old strict form
   (N2c, N2d). Silicon, all fail closed: F7a and F7c give Viper's own "Folding PL_tree__0(p_a__0) might fail ... insufficient permission
   to access PL_tree__0(loc(member(p, 2), 0)...)" in place of the sibling row; F7d the same two errors as the base; N2 and N2b "The
   precondition of method f_two__3 might not hold ... insufficient permission to access PL_tree__0(v_a__0)" in place of the pair row; N2d
   the strict row fails on two empty trees. So: an `internal` report where a `permission` one was meant, never a verification.
   Report-3 section 5's third admission says these cannot be stated from the text. They can: each is a function of `a` and the links, as
   the held rows are. What stands against a rule is record 0067 item 3 (no new row rule) and the lint's own docstring LINT:255-256 ("pair
   ... and liveness rows at a call are no lint rule"). So record 0073 items 6 and 16 and the lint disagree; one of them changes. As it
   stands it is not an admission of the kind item 16 defines.

4. SHOULD FIX - LINT:5529-5540, 5670-5673. The later instance's null fold is neither required at a later instance nor confined to one,
   and the check the admission names does not reach it. Lint clean: the null fold deleted at the caller's second instance (N1b), at the
   callee's (N1c), in `bad` (N1); put before the first and only instance (F10a); moved from the second instance to the first (N5).
   Silicon: N1b fails closed ("precondition of f_two__3 ... insufficient permission to access PL_tree__0(null)"); N1c verifies as the
   base does; F10a reports the base's two errors. Harmless both ways, since `fold acc(PL(null), write)` holds nothing. But report-3
   section 5 gives its presence to `viper_mutate.py`: that tool's classes (scripts/viper_mutate.py:17-27) are assert-dropped,
   exhale-dropped, clause-dropped, conjunct-dropped, bound-widened, amount-raised, guard-true. None drops a `fold` or an `if` block, and
   it mutates must-fail tests only. What does check the null fold is a must-verify test of two empty instances. Statable for Part A:
   required exactly when an earlier fold-on-demand block of the same predicate stands in the same run of consecutive blocks.

5. SHOULD FIX (a missing must-fail case) - LINT:5538, the `}` test of `guarded_null_fold`. Of 21 twins of the new rules that I ran on a
   scratch copy of scripts/ (TreeNodeTests, NestedShapeTests, then ListPredicateTests, GuardedUnfoldTests, WrittenListFoldTests,
   ListLoopTests), 18 are caught and 3 survive. Twin N (the `}` test removed) is the real gap: it would admit the fold on demand nested
   inside `if (a == null) { ... }`, where it runs only for a null `a`. The real lint refuses that form (mutant G2), so it is a test that
   is missing, not a hole. The direct test scripts/test_lint_viper.py:25973 has no such form. The other two survive only locally:
   D (`not qs.nullable` of a later unit: the declaration rule LINT:5883 refuses the same body) and T (the written fold's `not in nulls`:
   the stray block's `fold` line is refused by the net LINT:6031); both by reading, not run.

6. NOTE - LINT:5575-5578. A fold on demand over the constant `null` is admitted wherever a fold on demand may stand, for a one-link list
   too. F9 and F9b (the block twice, before the inserted unfold of `share`): lint clean, Silicon reports the base's two errors. F9c (after
   `label l_end`) is refused. Each makes one empty instance; I found no row of Part A that an extra `PL(null)` satisfies wrongly (every
   row over a node is under `!= null`, the leak rows exempt null). NOT DETERMINED: Part B's `decreases PL(p)` beside an extra empty
   instance; a mutant of a recursive function with a fold over `null` before its call settles it when Part B lands.

7. NOTE - the removed skips (report-3 section 1, last paragraph) are fail closed: reproduced. R1: a guarded null fold before the return
   tail's fold on demand in the ordinary loop of a3's own_list_limit_ordinary_loop_return: `loop_has_fold` (LINT:6588) reads the null
   fold's `fold`, `is_predicate_loop` goes from False to True, and the lint asks for the predicate loop's back-edge rows (2 problems).
   By reading: a null fold between two blocks of a return tail makes `return_tail_reaches_end` False (LINT:6948), so LINT:7020 refuses
   the first block; the misclassification skips `lint_loop_row_presence` (LINT:6449) but `lint_predicate_loops` (LINT:6840-6864) asks for
   the same rows, so nothing is weaker. A two-instance `return` inside a loop will turn the lint red, not admit anything.

8. NOTE - report-3 section 5, the other admissions hold. A dropped unit (P2: second unit gone from body and fold; P2b: first) is lint
   clean and cannot be told from a non-owning pointer member; body and fold are tied (P2c, P2d refused). The member `k`: not statable;
   its second sentence is wrong as written, the ORDER of units is checked (ascending `k`), what is unseen is which C member a `k` is.
   A unit of another node predicate: refused (P6 for the first unit, the existing test for the second).

9. NOTE - evidence pointers. My briefing names `a2-selftest-5`; the frozen `AUDIT_WT/build/cerastes-vir-selftest` writes
   `treea2_shared_subtree` as a2-selftest-2 to -4 have it (the fixture tree_sibling.vpr: 0 lines differ), not as -5 (114 lines differ)
   or -6 (145). The fixture's header says "expect: error assert:assertion.false @ L104 ... the one report"; Silicon with the briefing's
   command reports two errors on it (L104 and the leak row L111). The -6 form reports one. Refresh tree_sibling.vpr when the case
   settles (TreeNodeTests' docstring says the fixture IS that case). For Audit A.

10. NOTE, NOT DETERMINED, for Audit A - the guard of the null fold over a loaded leaf (list_pair.vpr: `if (loc(member(p_b__1, 0),
    0).v_ptr_struct_0_node == null) {`) reads a heap cell with no `perm(...) > none` conjunct, unlike the per-link null block. A path
    that reaches it without the cell ends in Silicon's own error at a line with no map entry. In a3's own_list_pair_same_stack it is not
    reached (one error, an earlier row). A must-fail test whose second site is not held while every earlier row holds settles it.

## The briefing's list, each tried

Refused by the lint (reproduced): null blocks swapped between links (F1); a null block testing one link's cell and another's value (F2),
without its `perm` conjunct (F2b), folding the link instead of `null` (F3); held row 2 over link 1 (H1), `> none` (H2), unguarded (H3),
under another variable's guard (H4), under `== null` (H5), over the root (H6); the block's fold over another instance (H7); an `inhale`
row (H8); the inserted unfold guarded by the second link's cell (F11), by a value cell (F11b), by no cell (F11c); a bare
`fold acc(PL(null), write)` (F12, N3); the null fold guarded by another variable (F10b, N4), by `!= null` (F10c), not adjacent (F10d),
twice (F10e), with two folds inside (F10f), with the fold on demand nested in it (G1, G2); fold rows of one link under a two-unit body
(P2c) and the reverse (P2d); the first unit of another declared node predicate (P6).
Lint clean: issues 2, 3, 4, 6 and 8 above. Silicon was run on F7a, F7c, F7d, P1, F9b, F10a, N2, N2b, N1b, N1c, N2d and their bases;
not on F7b, F7e, F7f, N2c, N1, N5, P2, P2b, F9 (each has a sibling that was run).

## Claims of report-3: reproduced

- `test_lint_viper.py`: "Ran 1952 tests in 650.954s OK". `test_lint_mutate.py`: 59 OK. `test_viper_tokens.py`: 110 OK (skipped=1).
- The four fixtures lint clean (CLI). The three tree fixtures equal a2-selftest-2 and the frozen binary's output (0 lines differ).
- list_pair.vpr equals a3's own_list_pair.c.c++20.vpr apart from comment lines; against 678cfbe8 it gains 4 guarded pair rows and 4
  null-fold blocks; list_pair.c's `expect:` lines are unchanged.
- The 32 files of F1's list in a3/vpr: "32 files clean".
- Section 0: the snapshot lint on the frozen binary's `treea2_*` and `listpc_*` files: "2 problems in 19 files", both treea2_leaf.vpr
  (:55, :125). (On a2-selftest-5: 4 problems; on a2-selftest-6: 19 files clean.)
- The removed skips are fail closed (issue 7).

## Not reproduced, not run

- The lint-owner's own 16 twins (no files of them; I ran 21 of mine).
- The whole-regeneration lint over a3/vpr (9342 files). The c23 mode of the tree tests.
