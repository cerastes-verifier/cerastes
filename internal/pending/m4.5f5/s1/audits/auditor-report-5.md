# Re-read AL-2 (M4.5f5 session 1): the lint's fixes at SNAP d2761a3d
(saved by the orchestrator from the auditor's hand-back, in substance; auditor instance a751c1ce9219dd89e, Fable;
its scratch copied to build/m4.5f5/s1/audit-al2-scratch/: s/ (S0_base, S1, S2, S3), o/ (O0), c/ (pmixed.c, ptwo.c))

## Verdict
The fixes do what report-4 says for one site, but hand-written Viper passes the snapshot lint (token check included)
while Silicon verifies a must-fail program: one form in the new rule's territory (issue 1), one through
`_is_block_site_of`, older and wider than this diff (issue 2). The new rule refuses Viper the encoder writes for a
holder of two node types (issue 3, fail closed).

## Issues
1. **BLOCKING (lint soundness, the new G rule)** LINT:6155 (`start`), 6159-6171, 6177/6186: each unit is checked
   against the LAST `R != null` before it; nothing checks one site per root in the contract list. Mutant S2 (from
   the a6 Viper of own_tree_adopt_left_drops_child.c c23, line 40): site + unit(link 0), then the whole site again,
   then unit(link 1): lint clean; Silicon: base 1 error (leak row), S2 "finished verification successfully" (every
   cell held twice: vacuous). Needs two link leaves on one root (M4.5f5's). Fix: all units of one root share one
   `start`, or the root's core lines stand once in the whole list.
2. **BLOCKING by nature (lint soundness), NOT introduced by this diff** LINT:5512-5519 (`_is_block_site_of`): only
   the core lines are counted once; any other `acc(loc(member(root, k), 0).[vd]_T)` may repeat. S1 (the int cell
   twice), S3 (a made-up member-7 cell twice): lint clean, Silicon verifies. Older: the same mutant on list_stack.vpr /
   list_pair.vpr is clean under the 2d5b283b lint (text only). Wider: a plain block site with no predicate (O0, the a6
   Viper of account_dispose_leak.c with one cell repeated in the `requires`): lint clean; Silicon drops the leak and
   reports the precondition at the caller; an uncalled function would verify. The lint names the threat itself
   (LINT:6129). Not determined: whether the plain-site form is a recorded admission.
3. **SHOULD FIX (fail closed)** LINT:6158-6171 (`unit_re` from the unit's own `pred`): a holder of a list and a tree
   (`struct both { CERASTES_OWNING struct node *items; CERASTES_OWNING struct tree *root; }`, probe c/pmixed.c) is
   verified by the encoder (rc 0, both modes) with `acc(PL_node__0(...))` and `acc(PL_tree__1(...))` after one site;
   the lint refuses it (2 problems). No test has such a holder. Either the chain admits units of several predicates,
   each over its own field type, or the encoder refuses the holder; a test pins it (invariant 2).
4. **SHOULD FIX (missing must-fail case)** LINT:6165-6166 (`mj is None`); TESTS:26053-26085: twin W4 (skip a chain
   element that is no unit) survives TreeNodeTests; under W4, A10 (the int member's two `acc` cells duplicated between
   the units) is clean. Add: two non-unit conjuncts between the units, one an `acc` of the site.
5. Note: report-4 §3's caveat states the wrong direction: a null fold whose run is broken is REFUSED (N8); the
   lowering emits the blocks back to back (lower.cpp 10362-10381, 10450-10460, 31864-31879, 19462-19468).
6. Note: a blank or comment line does not break a run (N3; W15 survives). Harmless.
7. Note: report-4 §1's redundancy claims hold (W5, W6, W7; W5 and W7 together fail two cases).

## Tried on tree_site.vpr:183 (refused): the same leaf twice; a unit of another root between; out of member order; a
unit behind the other root's site; site a, site b, units a, units b; liveness swapped; a conjunct between `acc` and its
liveness; an extra liveness; `p_a != null` twice; a unit over a leaf with no cell in the site; the units in a second
`requires`; the token `acc` twice; the other link's value cell twice. Null fold (tree_two_empty.vpr): missing at the
later instance, before the first, twice, run broken: all refused.
## Twins: 16 weakenings; caught W1-W3, W8-W14, W16; survive W4 (issue 4), W5-W7 (redundant), W15 (note 6).
## Reproduced: fixtures equal a6; the Silicon and lint results above; the frozen encoder on the two probes. Read: the
orchestrator's a6 lint logs (9454 clean; 4272 clean). Not run: the full lint test files; c++20 of S1-S3.
