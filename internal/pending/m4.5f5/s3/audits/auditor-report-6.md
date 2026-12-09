# Audit I3 (M4.5f5 session 3): item 3, nested ordinary loops that read a structure's first node
(SNAP-a 0c9655c0 against 517e4d77; SNAP-b 8b83d338 (scripts) against 0c9655c0; lint oracle = 517e4d77's; saved by the
orchestrator from the auditor's hand-back, in substance; probes in /tmp/claude-1000/s/204128943183/scratchpad/audit-i3/;
about 25 of 60 minutes)

## Verdict
No blocking issue in either half: no program verifies wrongly; no hand-written nested place passes the new lint while
Silicon accepts more than liveness. The nested place adds no assumption (two ghost assignments, one perm read, one
invariant, assert rows; no inhale/assume; the prelude identical). Three should-fix, notes.

## Issues
1. Should fix: no test pins `lifetime` at a nested INNER load any more (the retired pin was the only one; the new
   twins' lifetime rows are at the outer load). Ready twin: c/s4_freed_before.c (the head freed before the loops):
   `lifetime` at the inner load (L31) and a leak at L40 on SNAP's binary.
2. Should fix (process): an existing self-test pin edited outside the pre-approved list: selftest_cases58.inc:400,
   partl13_nested_loop_that_does_not_load_keeps_the_outer_place: `kl_lb_2__1__0` (0 times) -> `kl_lb_2__1__1` (0
   times): a tightening (the old string could never be emitted); the case's Viper byte-identical to Commit 4's; reported
   openly by the il-analyst2: needs the orchestrator's acknowledgement.
3. Should fix (record text): decision 0045's new note (lines 265-273) says the lint identifies the while "and its
   not-lost row": it does not require the row (deleting it, R1, or weakening it to < none, R2: 0 problems; Silicon
   verifies R1: invariant preservation covers the amount); the alias splits between snapshot and amount are not read
   either (as for the top-level place, Audit LL note 4).
4. Note: the refusing branch of the new gate (lower.cpp:23759-23765) is unreachable (an enclosing ordinary loop holds
   the inner load; an enclosing predicate loop is refused by check_program first, check.cpp:8343-8354; four triggers
   tried); no test can kill a mutant that drops it.
5. Note: lint admissions as for the top-level place (amount under an `if`; snapshot and amount under an `if`; a token
   over the leaf expression; an alias guard dropped): each refused by Silicon or harmless; the new rule widens none.
6. Note (pre-existing, not item 3): the lint refuses real output of a verifying shape: an ordinary loop that allocates
   and frees a block in its body, in a function whose requires holds a list site, emits `assert forperm x: Ref
   [PL_node__0(x)] :: x == null` at the body's scope end; both lints refuse the exemption (record 0069 item 12)
   (c/a2_open_block_single_loop.c on Commit 4; c/a1_open_block_in_outer.c verifies in Silicon). Fail closed (a test of
   this shape would turn check.sh red); no test has it.
7. Note: the older in-loop lb_ on real output stays refused (c/o3_older_form_nested.c: oracle 2, new 2).
8. Note: stale header text: tests/memory/own_list_loop_ordinary_nested_outer_keeps_place.c:4-5 names the retired pin
   as its twin and the old gate; the new tests' Pins lines cite build/m4.5f5/s3/item3-amendments.md (a build path).
9. Note: 9 of the 13 new negatives are `_post` twins (the return state not vacuous); the place-specific must-fails
   are frees_head, stores_head and the reader refusal.
10. Note: two new tests had an expect row added after their first run (frees_head L40, stores_head L37): checked,
    conservative, fail closed.

## Answers
No more than liveness, given back at every level (own invariant and not-lost row per level; free in the inner loop
invalid-free; return/continue out of the inner loop verify; joined state consistent). No predicate loop at any depth.
The snapshot cannot read an unframed cell (guarded on the very cell it reads; a label before the inner loop is emitted
before the snapshot). Vacuity: none (all nine positives, four probes). Lint positive identification: 33 single-edit
mutants of real nested output, all refused but the amount under an `if`. Every other in-loop lb_ stays refused.
Commit 4's lint fix is right and narrow (C2 refused at its declaration only; NodeCycleTests 19 OK; 854 files of Commit
4's regeneration that declare a PL_ predicate clean).

## Reproduced / not run
Self-test on SNAP 4316 + 1030 (only the flip and three new cases differ from c4f); Silicon on the three lc cases;
regeneration (hook) of 399 loop tests: 346 identical, 20 new, 33 no Viper; negatives rerun; new lint on real output 0
of 52 refused (oracle 36); oracle vs new over 102 Commit-4 lb_ files 0 differ. Not run: check.sh, run_tests.py, c++20
in Silicon, the full lint suites, mutate.py, viper_mutate.py, the docs build, Silicon on lint-refused mutants.
