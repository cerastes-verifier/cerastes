# Re-read AL-3 (M4.5f5 session 1): the lint's fixes at SNAP b5153cb7 (diff d2761a3d..SNAP, scripts + tests)
(saved by the orchestrator from the auditor's hand-back, in substance; auditor instance ad11fc1c70080d0da, Fable;
scratch copied to build/m4.5f5/s1/audit-al3-scratch/: sil/ mutants, maps, R*.sil.txt, sil.out; c/ encoder probes; tw/)

## Verdict
The literal forms of AL-2's issues 1 and 2 are refused (S1, S2, S3, O0; a bare `acc(L)`/`acc(L, write)` twice across
clause lines, in a loop's invariants, in one `exhale`). Neither hole is closed: a root instance beside the block site of
the same root passes the lint and Silicon verifies a must-fail program (issue 1); in a contract with no instance the
same duplicate as O0 passes under any other spelling (issue 2). AL-2's issue 3 (the holder) is fixed; nothing wrong
in what the generalized chain admits. Four weakenings survive the new tests (issue 3).

## Issues
1. **BLOCKING (lint soundness; older than d2761a3d, inside the new rule's territory)** LINT:5506 (`acc_duplicate` counts
   only a conjunct starting with `acc(`), LINT:6198 (`pred_arg_root(pred, x) == x: continue`), LINT:6241-6253. T4 (on
   S0_base.vpr, own_tree_adopt_left_drops_child.c c23, `requires` line 40): `acc(PL_tree__0(p_t__0), write)` and its
   guarded liveness appended after the site of `p_t__0` and its units; T4b the pair before the site. Lint clean (token
   check too); Silicon: base 1 error (leak row 138), T4 and T4b verify. The encoder never writes it (c/e3.c: rc 2, "an
   atom ... beside an instance of a predicate in one contract"). The list form on list_pair.vpr:40 and T4 on
   tree_site.vpr:183 add no problem under the d2761a3d lint either. Fix: a root with an admitted site segment in a list
   is not the argument of an instance of that list, and the reverse.
2. **BLOCKING by nature (AL-2 issue 2 only narrowed)** LINT:5504-5510, 6148-6158. On site_plain.vpr (`requires` of
   f_account_dispose__2, line 106, L = `acc(loc(member(p_myAccount__0, 0), 0).v_int)`), each lint-clean (text and token
   check), Silicon as AL-2's O0_mut (leak row gone, the caller's precondition fails): guarded (`(p != null) ==> L`,
   `true ==> L`, token and liveness under the guard); amounts (`acc(L, 1/2)` beside the bare one; `acc(L, 1/1)` twice;
   bare + `1/1`; `acc(... d_int, 2/3)` twice; LINT:5509 skips every amount but `write`; the encoder writes no literal
   fraction in any of the 9454 a6 files); conditional `(true ? L : true)`; an unparenthesized mix (`and_chain` None,
   LINT:5504 skips it silently); respelling (`0 + 0`, `0 * 1`); the alias `loc(member(loc(block_of(p), offset_of(p)),
   0), 0)` (an admission). Refused: `let`, `wildcard`, `(res)`, `(0)`, `acc (L)`, `acc(L, (write))`,
   `acc((loc(...)).v_int)`. Root cause: in a contract with no instance nothing identifies a permission conjunct
   positively; the new rule is a deny-list over one spelling (in an instance-holding method the same forms are refused,
   T1-T3, T5-T9). Fix direction: admit in a plain contract only the encoder's `acc` forms, count locations over all,
   refuse a clause whose `and_chain` is None when it holds an `acc`. No uncalled-function variant built.
3. **SHOULD FIX (missing must-fail cases)** TESTS:26098-26167: weakenings passing all 19 TreeNodeTests: TW6 (the
   contract rule only for methods with a body; no bodiless case), TW8 (per clause instead of per list), TW5 (`inhale`
   dropped), TW9 (`__wf` skipped); TW3 redundant; caught: TW1, TW10, TW11.
4. Note (holder rule): units out of member order, wrong predicate over a leaf, an undeclared predicate: refused.
   Admitted at text level (older: `_is_block_site_of` admits any `[vd]_T` cell of the root): a `PL_tree__1` unit over
   member 0 through made-up tree-typed cells (Hd), the made-up cells alone (He), a third unit over a made-up member 2
   (Hf); judged fail closed in a method with a body; not determined for a bodiless function's `ensures` (LINT:6179
   skips bodiless methods for every unit and site rule).
5. Note: the contract rule reads `__wf` methods' `requires` too (stricter, harmless).
6. Note: the skip of `alloc_*`, `zero_*`, `copy_arr_*`, `program_start` (LINT:6150): whether `zero_*`/`copy_arr_*`'s
   exact-shape rules refuse a duplicated `acc`: not determined.
7. Note (tests/): the two `free_*_dangling` twins' `expect:` moved L27 -> L29 with two body lines added; new files;
   whether that counts as approved under invariant 1: not determined (question 160 covers a new test's first-run
   correction).

## Answers
Every literal form refused; a quantifier does not escape (decision 0059's `forall` shape rule, Q1, Q2 on
insertion_sort_array.c.c23.vpr:37); the holder rule admits nothing the encoder never writes for the three forms asked;
no admission wrong (the encoder rejects `owns_block` of one pointer twice, c/e1.c, c/e2.c; no `inhale` in the a6
files).
## Reproduced: TreeNodeTests 19 OK at SNAP; twins TW0, 1, 3, 5, 6, 8, 9, 10, 11; the snapshot lint over 20 mutants
(3 problems: the bare duplicate, T4c, `let`); Silicon on 17 files; the frozen encoder on e1, e2, e3 (rc 2 each); the
d2761a3d lint on T4 and its list forms. Not run: the full lint test files; the whole-regeneration lint; c++20 forms;
Silicon/token on Hd, He, Hf and site_plain.vpr:32 `ensures` mutants.
