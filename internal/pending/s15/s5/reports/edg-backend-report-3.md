# edg-backend report 3 (S15 session 5: the proof on snapshot m3 = 2816e5394a)
**Outcome: the proof against the base STANDS; one thing to look at. m3 does not land in any case (Audit M3 failed, your log 19:56Z).**

Result lines and evidence: `$S/M3-PROOF` [R].
- Viper: 37,672 base files, 0 differ. Self-test: 11,894 base files the same, 6,017 / 1,939 cases, 0 problems.
- Refusals: for every base run the same as m2 (only the changes of 1540, 1545 and Part P's two texts).
- 1545's base files not rerun, as you said. I see no way their outcomes change: the three verified ones have no contract without a body and no loop (read from base-wt); the two still refused are in the record comparison.

## To look at
m3 VERIFIED (both modes) the snapshot's copy of `tests/memory/negative/const_mem_reject_silent_no_owns_back.c`: a contract without a body, `requires(cerastes_owns(g))`, `ensures(r, cerastes_owns(*r))`, no kept clause, where `g` is `static struct k g = {1};` with `struct k { const int v; }`. By 1549 (a)'s words ("a whole-object cerastes_owns over a structure with const members is refused unless its ensures says each kept its value") it should be refused [R: rule text in questions.md]. That the object is a `const` object (C23 6.7.3p7), so that no right library writes it, may make the acceptance harmless [I]: not mine to settle. The working tree's copy of the test is another program (a heap pointer) and is refused at L16, so whoever rewrote it may have seen this; no note of it in the reports I searched (test-mutator-b state, edg-backend-d report and state, orchestrator state).

## Records
- The record deriver now takes `--keep-failures`: a run it cannot read as a rejection stands as `<not-a-rejection>`.
- Also changed after the snapshot: `const_mem_loop_heap_place.c` and `_wrong.c` (a helper with `malloc`/`free` added). All three behave as their expect lines say with m3's binary (6 runs through memrun, one at a time).

## Counsel calls
None.
