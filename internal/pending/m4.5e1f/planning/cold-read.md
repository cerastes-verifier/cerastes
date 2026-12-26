# The cold read of the plan's draft, and its re-read of the repairs (Plan agent, Opus, read-only; 2026-12-26)

Both reports verbatim. Every finding is repaired in the plan as saved; the plan's record number was 0080 when these were written and is 0081 now.

## First read

**Verdict:** two BLOCKING findings. The least statement and order D are themselves sound. Nothing was built or run; I read code, plans and spike outputs.

## BLOCKING

**1. Two self-test cases flip in Part A and are not in §2's list.**
- `src/viper/selftest_cases37.inc:10218-10250` (read) generates `e1e2e_rrcall_u_meet_kept_fail` and `e1e2e_rrcall_u2_meet_kept_fail`. Each runs `keep_cell(&u.m[1][1]); g(&u, &u)`, where `g` has two `reads(*p)` atoms with array parts.
- Both expect `permission` at the second call. This is item 3's "array parts of a `reads` site", and the kept cell is not the first slot.
- With the least, each amount is (1/2)/3, so the sum 1/3 fits in 1/2 and the call passes. The local structure then fails `lifetime` at its scope exit (inferred).
- Category and C line both change, which is §8's "stop and ask", and the 15-minute rule does not cover expectations. T-A would not find it early: it inventories only the cases that *order D* moves.
- **Repair:** add both as F8 and F9 for the owner now. Make T-A also list every self-test case with a keeping callee.
- Session 2 has the same gap. These cases expect `permission` at the loop and flip under item 6 (inferred): `rngd_two_reads_keep_entry` (`cases30`:1881), `e1e2f_mploop_keep_entry` (`cases38`:3654), `e2c3b3_loop_keep_entry_fail` and `e2c3b3_loop_two_reads_keep_entry_fail` (`cases43`:3859, 4007). Name them too.

**2. The smoke probe cannot see the failure it is there for when the count is symbolic.**
- The inhaled formula is `(C > 0) ==> …`. If a builder mistake left it with no model, Silicon would keep the path with `C <= 0`.
- `assert false` would then still be reported through that path. T-S row 4 ("stop: unsound"), the smoke twins, the sweep and the acceptance line would all pass on a cut path (inferred from the formula).
- The planning's pins escape this only because their contracts say `n > 1`. A false `CERASTES_CHECK` twin has the same hole if `n` may be 0.
- **Repair:** make the probe `assert !(C > 0)`, or `assert !(g && C > 0)` for a guarded atom, and require it to be reported. Give each false-check twin a `requires` that makes the range non-empty.

## NOTES to fix before Commit R

**3. §3 item 1 (b) states a wrong fact; the conclusion survives.**
- A `var` in the middle of a body does not run where it stands. Silver's `parser/Translator.scala:198-207` moves it into the enclosing `Seqn`'s declarations, and `CfgGenerator.scala:201-207` emits those at the *start of the enclosing braces* (read).
- The correct argument has three parts:
  - Each entry into the braces gives fresh values.
  - The only back edges are `while` loops, whose bodies are braces.
  - The encoder refuses jumps into a block (`encode.cpp:47011`) and backward jumps (`encode.cpp:47006`), so a path meets each `inhale` at most once per entry.
- T-L's mutant "`var` lines moved to the top" is therefore the same program to Silicon when the statement is not in a nested block. Expect it in the "sound text" row.

**4. Item 7 (2) cannot match rows and matrices.**
- "Refused unless it is the **third** line" contradicts item 1's extra `var` per inner binder. The `inhale` is the 4th line for rows and the 5th for matrices.
- **Repair:** "the last line of a least statement".

**5. Item 7 (2) and T-A row 4 do not fit a function that holds a string literal.**
- `literal_lend_cap` (`lower.cpp:14489-14498`, read) first binds the dividend, `t__a := <the minimum>`. It then binds the amount from `min(t__a, write / D)`.
- The statement stands before the *dividend's* binding, not the amount's. Read literally, T-A says "stop" and the lint refuses the text.
- **Repair:** say "the next binding: the amount, or in a literal holder the dividend that `_cap_local_ok` admits". Add one self-test case with a literal.

**6. "`lm` is used once" is false as text.**
- `min_perm` (`lower.cpp:408-411`) writes each operand twice, so `lm__0` stands many times in one amount (`min/…two_atoms_pin.c23.one.vpr:190`).
- **Repair:** "in one binding only". Have `unleast.py` replace every occurrence.

**7. Items 3 and 4 say `owns_range` and `reads_range`, but element atoms are the same kind.**
- `owns(p[i])` is a range atom of one slot (`lower.cpp:13038-13063`). F6's L33 is exactly that (`set_y`, `cerastes_owns(p[i])`), so item 4 read literally does not give F6.
- **Repair:** say in item 4 that element atoms are included. In item 3, let `reads(p[i])` keep the first slot: one slot is its own least.

**8. F1 and F2 need more than "verified".**
- A positive under `tests/memory` must carry `// expect: native-ok` and be the `twin:` of a must-fail `error` test (`scripts/run_tests.py:478-517`).
- **Repair:** F3 can name F2's new file as its twin. F1 needs a new negative.
- No other test names the moved files. Five `tests/viper-smoke/memory/s45_r_*.vpr` comments and the text at `selftest_cases43.inc:4857` do mention the pin or its behaviour, as does `internal/encoding.md`'s last sentence on question 238.

**9. A lint test that must change is not listed.**
- `scripts/test_lint_viper.py:216-220` asserts that any tagged `inhale` or `assume` passes. The plan lists only the token test's pins.

**10. Two generic walkers will not see the new statement.**
- `poison_in` (`lower.cpp:1063-1095`) and `lstmts_mention` (`lower.cpp:38956-38975`) read only `expr`, `args` and the bodies. Parts kept in new `LStmt` fields would escape the poison check, which is a fail-closed internal error.
- **Repair:** keep the parts in `expr` and `args`, or extend both.

**11. New `lint_mutate.py` classes can join a family by accident.**
- Families are slices of `CLASSES` by index, and S15 has moved those boundaries.
- **Repair:** add the new classes outside every slice and re-check after each merge.

**12. The collision table lacks three places, none edited by session 1.**
- They are `_lint_globals_rows` (`lint_viper.py:3031`), the comment block at `lint_literals` (23882-23895) and `held_keys` (`lower.cpp:28940`). The last matters to session 2.
- S15's worktree had no uncommitted change when I looked, and its tip is still `9604346b7e`.
- S15's plan names no edit to `array_copy_stmt`. The table's "perhaps, Part M" is a fair guess.

## Checked and found sound

- **The formula always has a model.** For `C > 0` the outer range `[lo, lo + C)` is non-empty whatever the base (null, unknown block, any offset). Inner bounds are positive literals, not `len(...)` terms (`lower.cpp:6406-6450`). `perm` is total, and Silicon's only side assumption is that a field permission is at most `write` (`HeapSupporter.scala:323-373`).
- **A wrong `lm` cannot accept a program.** `none < amount` and `amount < write` are still asserted (`lower.cpp:20641-20646`), then the marked rows. The callee returns what it was lent.
- **The trigger of item 2 affects completeness only**, given that `lint_least` itself is right.
- **Statement placement.** An item's statements are pushed together (`lower.cpp:22781-22787`), so the lines cannot be separated. Loop conditions are lowered separately, not copied.
- **Order D.** Between the shape row and the marked rows there are only asserts, empty case splits and assignments to fresh locals. The base, count and offset are bound before step "1.". Every row remains, so no error can disappear from a wrong program.
- **F4 to F7 look complete for the tests.** I listed every test that expects one category twice at a line. `range_struct_pairings_forwarded.c`, `range_struct_past_end_live.c` and `range_struct_past_end_owns_callee.c` also have two `permission` lines, but from cell, liveness or separation rows that order D does not move.
- **Default deny** leaves no tagged `inhale` or `assume` accepted, if `lint_least` runs before the first view and the older tag rule stays.
- **The sum form and `if (g) { }`** do not break the bound's derivation: the row's amount is discarded and the statement stands outside the guard.
- **`unleast.py`.** The first slot is recoverable: put the range's lower bound for `k` and 0 for inner binders. For a copy it is the bound variable itself (`perm(t__N.f)`).
- **F3's L30** is `return 0;`.
- **Item 6.** I see no wrong program verifying: the rest of the share stays in the frame and returns after the loop.
- **Numbers.** 1900 to 1949, record 0080 and `selftest_cases108.inc` are free on `main`, `s15`, `m5b`, `s18` and `vlibc-more`.
- **Rules.** Fable calls, question routing and the test budget agree with handoff §4 and `orchestrator.md`.

**Not checked:** the lint survey's claims beyond the functions cited here, the count of about 720 programs, and lemma or C++ method names against "a bodied `f_` method".

### Critical Files for Implementation
- /home/matt/Documents/cerastes/cerastes/src/vir/lower.cpp
- /home/matt/Documents/cerastes/cerastes/src/viper/emit.cpp
- /home/matt/Documents/cerastes/cerastes/scripts/lint_viper.py
- /home/matt/Documents/cerastes/cerastes/src/viper/selftest_cases37.inc
- /home/matt/Documents/cerastes/cerastes/src/viper/selftest_cases30.inc

## Second read, of the repairs

**Verdict:** one BLOCKING cluster, all in item 6 and the session 2 flips. The Part A repairs hold. Nothing was run.

## BLOCKING

**1. The flip class is wrong for all four session 2 cases, (b).**
- Each function's `ensures` promises the range back (`selftest_cases30.inc`:1829, `cases38`:3617, `cases43`:3866 and 3950, read), and slot 1 stays short after the keeping call.
- So none can "verify", and none has a local whose share was kept.
- Once the loop passes, each fails `permission` at the function's return: "returns without the permission to read … it borrowed" (`lower.cpp:26419`, read; outcome inferred).
- The plan makes any other outcome a stop, so session 2 stops on built-as-designed code.
- **Repair:** state their flip as "`permission` at the loop → `permission` at the closing brace", and get the owner's word on that.

**2. Item 6's snapshot fails where two read places meet.**
- `kr := min(amt_k, least)` has no divisor, while the entry rows take the sum form.
- Take `rngd_two_reads_keep_entry` with `p == q` and both amounts `a`. Slot 1 holds `2a`, and the callee keeps half, leaving `a`. Then `kr_p = kr_q = a`, so the row asks for `2a` and fails at the loop as today (inferred, by arithmetic).
- `e2c3b3_loop_two_reads_keep_entry_fail` can meet the same way. Part P's positive "two places that meet" would fail too.
- It fails closed.
- **Repair:** `kr := (n > 0) ? min(amt_k, least / M) : amt_k`, with `M` the number of read range places that may meet this one, itself included (those `range_row_amount` does not skip). The sum at a slot is then at most what the slot holds.

**3. Two more session 2 cases are missing.**
- They are `rngd_two_reads_eat_entry` (`cases30`:1900) and `e2c3b3_loop_two_reads_eat_entry_fail` (`cases43`:4294).
- `eat` has `reads_range` and no `ensures`, so it is a keeping callee, and `p == q` is required.
- With the divisor both flip like finding 1's. Without it they stay at the loop, though the new `none < kr` row may change their pinned row count (2U).
- **Repair:** list both.

## NOTES

**4. (a) Yes, the probe can be reported while other states are cut.**
- Silicon checks it per path, and one path covers many states. A wrong witness bound such as `lw < lo + 1` would cut only the uneven states.
- **Two cheap fixes:**
  - For a guarded atom, probe `assert !(g && C > 0)`.
  - Run the sweep on every program, not only those with a non-empty `requires`. `!(C > 0)` needs no such filter; examine the unreported ones.
- **A stronger net, per shape (untested):** use a program with `n == 3`. In place of the `inhale`:
  - assign `lm` and `lw` the smallest of the three written-out `perm` terms and its slot;
  - declare a fresh `k0`;
  - `assert RANGE[k0] ==> lm <= perm(R(k0).f)`;
  - `assert RANGE[lw] && lm == perm(R(lw).f)`.
- Both must **verify**. That shows a witness exists in every state of every path, and it puts no `perm` under a quantifier.

**5. (d) "One slot is its own least" is false for a leaf with inner binders.**
- A leaf carries `count` and `count2` (`lower.cpp:3478-3501`, read). `reads(p[i])` over `struct B { int a[4]; }` is one slot and four cells.
- After `keep_slot(&p[i].a[1])` the first cell overstates the share, so the false alarm remains (inferred).
- **Repair:** keep the first slot only where every leaf has `count == 0`.

**6. §4's proof line is stale.** It says "changed cases = §2's two and the new" (plan line 363). It should say four, plus cases whose *text* alone changes. I expect the two `eat` cases (the keeping call is itself a range lend) and `e2c3b5_kept_two_reads_meet_ok` and `e2c3b5_kept_outside_ok` (`cases43`:4856, 4864).

**7. §6 gives nobody the older self-test files.**
- `il-analyst-T` owns only `selftest_cases108.inc` and two lines of `selftest.cpp`. Part A assigns the flips in `cases30` and `cases37` to it, and Part D re-indexes `cases30`, `36`, `37`, `38` and `43`.
- **Repair:** name an owner for each part.

**8. §7 has no Silicon run for self-test cases.**
- Its self-test row says "no Silicon", so the four flips, the `least_*` cases and their smoke twins would first meet Silicon in the full check.
- **Repair:** add a row for the new and changed cases before Commits 1 to 4.

**9. Acceptance does not mention the self-test flips.** Add them to Commit 1 and to session 2.

## The rest of (b) and (c)

- **Part A's four cases: the class covers them.**
  - `rngc_reads_meet_kept`: its `f` has no `ensures`, so it verifies.
  - `rngc_reads_meet_kept_local`: `lifetime` at the array's scope exit.
  - `e1e2e_rrcall_u_meet_kept_fail` and `…_u2_…`: 1/6 + 1/6 fits in the 1/2 left, then `lifetime` at `u`'s scope exit.
- **Item 2 covers every keeping callee here.** `keep_slot`, `keep_cell` and the three pins' callee give back only `live`, which is not a partner of `reads`. No `ensures` at all means no partner, so the callee keeps. The test reads only the contract, so a declared-only callee is covered.

Repairs 3 to 6 and 8 to 12 of the first round read correctly, apart from finding 5.
