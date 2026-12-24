# Advisor report 1: S12 session 1, checkpoint before Commit R

**Verdict: proceed after the changes** (two edits to the record's text are blocking, both one clause; no stop, nothing for the owner). 4 questions settled, 0 the owner's.

## Questions

**Q-a. T-A's row 1 applies.**
- Soundness: no soundness content. Neither qualification lets a verdict depend on the unassigned value.
- Ruling: settled. "T-A is row 1: the two spellings are not reads on a path that does not assign the local. Under `!g` the consequent is not evaluated (or the rows stand inside `if (g)`); after `assert false` the path has failed or is infeasible. The record states both."
- Why: an unassigned Viper local and a havocked loop target are both unconstrained, and nothing emitted assumes anything about either (no `inhale`). `t__<n>` is fresh per site (`new_temp`, lower.cpp 24941); `out_<n>` and `exm_L` are assigned only by return rows, each on a path that ends, so no path has an assignment, then a loop, then a read. In a `noreturn` function nobody assigns `out_`/`exm_L` at all, before or after: nothing changes there. `out_<n>` is also bound by the method's `ensures` (34171 to 34175), which an unassigned value fails. The store survives the out-edge (Executor.scala 96 to 104 replaces `h` and `invariantContexts` only).
- The alternative: row 4, a stop for the owner, over two texts that are today's byte for byte.
- Agrees: yes. The one place your "havocked before, initial after" really occurs is missing from the draft: finding 4.

**Q-b. Drop the node-variable admission.**
- Soundness: fails closed (the test suite's lint refuses; no user verdict). Moving rows out of a loop can only turn `body_local_of` from true to false, never widen it (lint_viper.py 8049 to 8061).
- Ruling: settled. "Not built: no emitted text names a loop's own node variable in a landing; T-L's table builds an admission only from a refused line, and none was refused (the base lint over all 113 moved programs and 37 self-test files)."
- Why: T-L row 1 is positive identification from a text; the consumer rule. If the first regeneration or a new test shows one, T-L row 1 builds it then; it is not a stop. The record should say that and name a home (finding 6).
- The alternative: admit a shape no emitter writes, which widens a default-deny lint.
- Agrees: yes. List it as a deviation (the plan's 9a sentence and Part L's fixture "a loop's own node").

**Q-c. The mixed shape, from Commit L.**
- Soundness: fails closed (stricter lint only).
- Ruling: settled, take it. Each method is wholly old or wholly new, which is still "both shapes admitted" (question 1110). It is vacuous on the corpus until Commit 1, where (1) subsumes it; the base regeneration's lint result cannot change (no base method names `l_ret__`).
- The alternative: the plan's split, which leaves a half-landed method unread between the commits.
- Agrees: yes. A deviation for the status entry.

**Q-d. Three more self-test cases.**
- Soundness: no soundness content; it closes a coverage gap (invariant 2).
- Ruling: settled, add them, with two conditions. Each gets a failing twin whose error stands on a row that reads the local (`t__<n>`, `out_<n>`), not only a verifying case. The guarded case has a path with the guard false, so Q-a's first spelling runs through Silicon in a landing.
- The alternative: the three `t__` paths and `out_` reach `main` with no landing that assigns them.
- Agrees: yes, but the guarded case is refused by 9a (4) as drafted: finding 1.

## Findings (the text `commit-r/0038-s12.md`)

1. **Blocking (text; fails closed). 9a (4) omits the guarded temporary** (line 67: "an `if` that holds only `assert` lines"). `block_returns` writes `if (g) { t__<n> := … }` (lower.cpp 24942, `assign_guarded` 22156 to 22161; T-A's own table, report line 40). The kinds were read in the self-test tails, which have none (0 of 2,936; I reproduced the count). The corpus has it: 92 such lines in its 23,465 value-return tails, e.g. `base/vpr/tests/memory/negative/struct_array_loop_owner_member_free.c.c++20.vpr` 283 to 285. As drafted the lint refuses a correct landing, and your second Q-d case is one. Fix: "an `if` that holds only `assert` lines, or the one assignment of a guarded temporary `t__<n>`". No other kind is missing in those tails (no `inhale`, `unfold`, call, store or `else`).
2. **Blocking (text). "Sound because", lines 25 to 26: your doubt is right.** "No statement of the loop can have reached it (it had no permission to it)" is false where the loop carries a fraction and the frame keeps the rest: the loop reads the place through its own share. Silicon's join then adds the amounts and assumes the two values equal (StateConsolidator.scala 134 to 139, `snapEqs`). Fix: "which no statement of the loop can have changed: the loop held none of that share, and where it carries a fraction of a place whose rest stays in the frame it held less than `write`, so it read the place and never wrote, freed or handed over the whole; the join adds the amounts and takes the two values as equal, which they are for that reason". Consequence for Audit A's briefing: "the landing must know no more than the body did" is not the test. The landing soundly learns that a place the loop only read kept its value from before the loop; the test is "no more than is true at the `return`".
3. **Should fix. (5) is weaker than the plan's and the draft does not say so** (line 68; the brief calls it "without exceptions"). The plan asked for the `return`'s own position; the draft asks for one position per landing. The reason is real: no `goto` line and no `res :=` line has a map entry (0 of 26,391 and 0 of 23,661 in the base corpus), so the text does not give the `return`'s position. Say so, and say what covers it: two landings' bodies exchanged lint clean (lint-owner report line 110) and T-U cannot see it on the corpus (never two landings in one method), so the three-returns twin, with its error at the second `return`'s line alone, is the must-fail run. Keep that twin.
4. **Should fix. Lines 42 to 44 leave out the fall-through** (T-A report line 54, "and a non-void fall-through"). In a returning non-void function with a list `ensures`, the leak row reads `exm_L` after the fall-through's `missing-return` row. That is the one path where the local was a loop target and no longer is. Add it, and replace "(the path has ended)" by "a path that reaches them has failed at `assert false` or is infeasible".
5. **Should fix. Lines 33 to 34 overstate T-A.** "None of the functions reads" holds only with two edges cut by argument (`call()`, and `result_splits` behind `track_mem()`: report lines 22 to 24). Name the two, so Audit A reads them.
6. **Should fix. "Not built" (lines 83 to 84) has no home.** Add: the home (`m4.8.md`, beside P1 and P2), and "a text that needs it is T-L's first row, built from that text".
7. **Note. Commit R stages by path:** the eleven files of `internal/decisions/` only. `doc/modules/ROOT/pages/memory.adoc` is modified and 31 tests are untracked in the worktree; the page must not land before the lowering. Nothing is staged now.
8. **Note. Commit L's proof "over the new-shape texts 0 refused"** cannot hold for `own_list_loop_handover_then_return.c` (both modes): the copy of `move_ret.py` puts a call in that landing, and (4) and (5) must refuse it. Fix the copy's `void` cut or expect exactly those two refused, and say which in the proof.
9. **Note, for T-L's battery and Audit L.** No mutant adds a plain `exhale` of a leaked block to a landing (it could hide a leak from the leak row). Run it against a leak twin; T-L's rows 3 and 4 decide.
10. **Note.** `apply.py`'s three anchors each occur once in 0038 and its ten target records each exist once without "S12 amendment"; the pointer lines cite items that exist. Line 16's `… if False else …` is dead text.

Whether 9a leaves a landing unread: I found no unread statement kind beyond findings 1, 3 and 9. A row left in the loop before its `goto` is checked in a weaker state, so it fails closed; a dropped row is the mutation lane's.

## Checked
- Read: the brief, the plan's Context and §0 to §3 and §7, the state log, both reports, the draft and `apply.py`, the cold read, the lint survey's traps; lower.cpp `ret()`, the epilogue, 10950 to 10972, 22140 to 22162, 23505 to 23530, 24925 to 24960, 34160 to 34180; lint_viper.py 8025 to 8135; Silicon's `handleOutEdge` and `merge`; `internal/questions.md` 31 to 43.
- Measured, read only (text scans of `S/base`, no build, no verifier): the kinds in every value-return tail of the corpus and the self-test; map entries on `goto` and `res :=` lines.
- Taken from the reports unverified: T-A's call graph and its "nothing else assigns"; LoopDetector's one out-edge per loop; the lint-owner's runs; the spike results; reachability of a node variable in a landing (I found no path, and did not prove there is none).

## Needs
- Nothing blocks Commit R once findings 1 and 2 are in the text. Before Commit L, the lint-owner should run its kinds census (`tails.py`) over the corpus's tails as well, `void` ones included (a text scan, no verifier): mine covered value returns only.
