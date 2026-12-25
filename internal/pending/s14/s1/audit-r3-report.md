# Re-read R3 (Opus), S14 session 1: the repair of R2's items in the Viper lint (a75486f791 -> ed40c07466), 2026-12-25 01:11 to 01:26 EST

**Verdict: nothing blocking; two should-fix, both small (one missing test, one text that calls an unsound gap harmless), and notes. No new admission that lets a wrong program verify; the break-label rule covers less than its record says.**

This text replaces the draft of 01:24 that was copied to `internal/pending/s14/s1/audit-r3-report.md`: counts corrected (question 1: 313 mutants; question 2: 55), the unfinished line of "Not reached" filled in, the probes' sources added. Both should-fix items are in 0c54636f69 and 5f0505c65b (read, not rerun).

[R] = run or read by me this session; [I] = inferred. `A` = `$W/build/s14/s1/audit-r3`. "Commit 1" = b608b658b5, "c4" = a75486f791, "new" = ed40c07466; `$W/scripts/lint_viper.py` is byte-equal to new. No inhale, assume, axiom or trusted row in the diff [R].

## Blocking
None.

## Should fix
1. **The condition that closes R2's item 2 has no test: remove it and every test I ran stays green.** (`scripts/lint_viper.py`, `_kept_test`: `return 0 if any(.. moved.match ..) else test`.)
   - [R] In a copy with that line `return test`: `KeptWalkTests` 47 of 47 OK, `JumpTests` OK, and all 4 mutants of `kept-jump-step-dropped` over `part_k/` are still refused.
   - Why: `test_a_break_behind_an_assignment_of_the_cursor_is_no_test` and the mutation class drop the step of `for_break.vpr`'s THIRD break. `_kept_test` looks only at the body's FIRST `goto`, which there is break 1 with its step, so Commit 1's rule refuses the mutant already.
   - A text that does need the condition [R, `A/t8.py`]: `for_break.vpr` without breaks 1 and 2 (lines 118-203 and 205-290) lints clean; drop also the step of break 3 (302-384): new 1 problem, condition removed 0. Add that as the test (both halves), and as a fixture or a mutant of the class if cheap.
   - The other rules are pinned: with the member arm, the global arm, the label rule, the order rule or the "is asked for none" arm disabled, 1 to 4 tests fail each [R].
2. **A text says the remaining gap of the break-label rule is harmless; it is unsound.** `scripts/test_lint_mutate.py:2469`: "a dropped test there only loses facts after the loop". It is the reverse: the paths that left by the test are no longer checked.
   - [R] `A/p/h1.c`: `while (more(i)) { if (i >= 10) break; ++i; } return 100 / (i - 3);`. As emitted: Silicon reports the division. Test dropped, the user's `break` kept: the lint accepts and **Silicon verifies**.
   - `internal/notes/s9.md` ("The rule that every loop keeps an exit ... sees a dropped test only where the loop has no other jump") is right but does not say "unsound", and its neighbours say "fails closed".
   - Record 0067 item 19's title "Every loop keeps its exit" and that bullet also leave out two texts that pass (both lints), each **verified by Silicon over a program that divides by zero** [R]:
     - `while (e)` turned into `while (true)`: no `l_brk` label, so the rule has nothing to read (`A/p/h3.c`; a kept walk `while (go)` is accepted too, not run in Silicon). This is the common form: 204 of 280 loops in the 736 texts at hand (`build/vpr`, `testdata`).
     - the test standing behind the loop's `}` instead of in it (`A/p/h2.c`, a do-while).
   - Each takes an encoder fault, the older lint had all three, and I see no cheap rule for them (note a). Fix the comment, and name the three texts as unsound admissions in s9.md and item 19.

## Notes
- a. **"Before it in its method" instead of "inside its loop" is the right choice** [R]. `switch`/`do ... while (0)` with a `for (;;) { return 1; }` followed by a (dead) `if (..) break;` prints exactly the shape of `h2`'s mutant (`A/p/j2.cpp` f1, f2), so "inside its loop" would refuse encoder output. In the 736 texts no label has all its jumps behind a loop's brace, so the stricter rule would cost only such dead code, if it is ever wanted.
- b. Test and label dropped together (a do-while) and a constant test (`if (!(true))`) pass, as before. The second is in s9.md, the first is not.
- c. The global arm admits only texts of failing programs, as the builder says: `cerastes_reads(g_go)` beside the list's instance is refused by the encoder (M8) [R].

## The questions
1. **`_kept_test`.** Admitted now and refused by Commit 1: only a stepless FIRST `goto` in `if (!t__N)`, `if (!loc(member(..), i).v_bool)` or the global form, with the cursor unassigned before it [R, 313 structural mutants of 5 fixtures: one such text, break 1 of `for_break.vpr` stepless; Commit 1 refuses `cond_flag` as emitted, so its 59 say nothing here].
   There `v == w_p`, the step does nothing, and the give-back repeats the fold on demand. [R] `for_break.vpr` with break 1 stepless gives the same single Silicon error as the original.
   - It refuses more than Commit 1: `if (!(..))` behind an assignment of the cursor (0 -> 1 problem) [R].
   - The assignment is seen inside an `if`; written with other spacing, as a call's target or in a list it is refused by item 1's rule; a second stepless jump, one inside another `if`, and a moved or dropped `w_p := v` are refused [R].
2. **`_kept_head_unfolds`.** Admitted now, refused by c4: the block dropped or moved behind the test, for the cursor (`cond_flag`), for the chain's link alone (dropped only) or for both (`cond_chain`). The root's block alone dropped or moved stays refused by record 0073 item 18's rule; every order "read before an `unfold` that stands there" stays refused [R, 55 mutants].
   **It fails closed** [R, Silicon]: 4 such texts of programs that verify, each one error, `perm(..) > none might not hold`.
3. **The break-label rule.** Texts that pass without the test: should-fix 2, note b.
   - Another loop's jump: in `walk_in_walk` either test dropped is refused; an inner jump to the outer label is refused by item 5. In ordinary loops it takes two faults (the loop whose jump went astray loses its own label's) [I].
   - A `goto` in dead code before the label counts as a jump. A `switch`'s label has its own number and its dispatch before it [R, `lower.cpp:23880`].
   - **Encoder output refused: none** [R]: 18 odd forms (`A/p/j1.c`, `j1.cpp`, `j2.cpp`: dead breaks, `do ... while (0)`, empty and nested `switch`, `continue`, `goto` out) are clean. By reading, each `l_brk` label is emitted behind an unconditional test or dispatch, or where `collect_jumps` found a `break` that is lowered to a jump.
   - Conditions a kept walk can print (`c->flag`, a call, `&&`, a `bool` parameter or local, `true`; C and C++): 14 texts clean. `*go`, `a[i]`, `o->go` and an address-taken local are refused by the encoder, so the literal index in the regex loses nothing.
4. **The tests that assert less.** No other rule relied on them [R, by reading]: `_kept_head_unfolds` returns nothing, and the chain's own rule has its own refusals. A dropped head `unfold` is now seen only by Silicon; an encoder that lost it would turn the must-verify tests of `while (c->flag)` and `c->next->value` red [I]. `viper_mutate.py` has no class for it.

## Not reached
`test_lint_mutate.py KeptClassTests` with the condition of should-fix 1 removed: cut when `build/s14/s1` was deleted at 01:26; only its class `kept-jump-step-dropped` was run (4 of 4 refused without the condition).
`run_selftests.py`, `run_tests.py`, the lint over a regenerated suite (the builder's 21593 files are his claim). 14 Silicon runs through `memrun`, one at a time. To rerun: the `old`, `mid`, `new` trees are `git archive` of the three commits with `internal` and `build` linked; all probes, mutants and logs under `A` went with that deletion.

## The probes of should-fix 2 (C, contract `CERASTES_ENSURES(true)`)
- h1: `bool more(int k)` declared only; `int i = 0;` invariant `i >= 0 && i <= 10`, decreases `10 - i`; `while (more(i)) { if (i >= 10) { break; } ++i; } return 100 / (i - 3);`. Mutant: the block `if (!t__0) { goto l_brk__1 }` dropped.
- h2: `requires k >= 0 && k <= 10`, same loop clauses; `do { if (i >= 10) { return 0; } ++i; } while (i != k); return 100 / (i - k);`. Mutant: the test's block moved behind the loop's `}`, before the label.
- h3: as h2 with `while (i != k) { if (i >= 10) { return 0; } ++i; }`. Mutant: the `while`'s condition replaced by `true`.
Only h1 was run in Silicon as emitted (it reports the division); h2 and h3 divide by zero by reading: both leave by the test with `i == k`.
