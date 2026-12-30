# Audit P (Fable call 2): record 0088 item 1, the order of two members — M4.8 session 1

Diff: `git diff 094257e544 0f42624a9f -- src/vir src/viper` (snapshot refs/tmp/m4.8-s1-p1). Builds: S/frozen/p1, S/frozen/base.
All probes: S/audit-P/probes/, outputs S/audit-P/out/<name>.<build>.{out,st,vpr}; tools S/audit-P/{run1.sh,errs.sh,pairs.py,g1cmp.py,paircheck.py}.
Every run local, one at a time, through S/tools/memrun; none was killed by a limit. No status 3 in any run.

## Verdict
**No wrong program verifies through the diff** (about 330 functions tried in C23, the position and execution sets in C++20 too).
The lowering is the record's, at every place I could reach. **One BLOCKING finding, on evidence and not on code (B1):** the
inverse tool `unorder.py` and the lint's draft both accept an unsound emission that is not the record's. For THIS snapshot the
gap is closed by a pairing check of mine over the complete tree (0 problems). Should-fix 2, notes 8.

## BLOCKING
**B1. `unorder.py` restores, and `lint_viper.py` passes, a complete-object test that stands with the plain offset comparison**
(`((A != null) && (B != null)) && (lvloc(block_of(A)) == lvloc(block_of(B)))) && (offset_of(A) < offset_of(B))`): two members of
one structure compared by their offsets in two blocks, the unsound lowering the record replaces (`check(pz < pa + 2)` would verify).
- Why: `S/tools/unorder.py:83-91` takes back each complete-object test by itself and counts it in `done` (l. 90), so neither
  "declared and no ordering taken back" (l. 116) nor any pairing rule sees that no C's order stands beside it. Its self-test
  "an ordering on one complete object with no rank" (l. 250) is refused only because that sample has no declaration.
- Programs (mutants of p1's own output, on disk):
  1. `S/audit-P/out/mut/tests/memory/ptr_spec_order_statement.c.c23.vpr` (l. 42; the file's ONLY `rank` use replaced, the
     declaration left): `unorder.py out/mut out/mutbase` -> "restored by the inverse 1, failed 0". The lint reports only the
     orphan declaration.
  2. `S/audit-P/out/mut2/doc/modules/ROOT/examples/memory/pointer_order_statement_error.c.c23.vpr` (l. 78; one of two uses
     replaced): `unorder.py out/mut2 out/mut2base` -> "restored 1, failed 0"; `python3 S/p1-wt/scripts/lint_viper.py <file>` ->
     "1 files clean".
- Base: not applicable (tools of this session). The code under audit does not emit the shape: `one_complete_object` has two
  callers (`lower.cpp:8807`, `8846`), each with `c_order`.
- Closure for this snapshot (mine): `python3 S/audit-P/paircheck.py S/p1proof/vpr S/audit-P/out/restored-p1proof.list`: in the 52
  restored files 86 statements and 28 code rows; every complete-object test stands with C's order of the same two operands (same
  line for a statement, same method for a code row). The same over the 17 restored self-test files: 16 and 12. (Its "ODD" lines
  are the base's own `if (lvloc(..) == lvloc(..)) { }` in three tests, byte-identical in the base.) Both mutants are flagged.
- Fix (no src/ change): in `unorder.py` take back a complete-object test only together with C's order of the same operands
  (statement: `(test) && (C's order)` as one shape; code row: a taken-back C's order of the same operands in the same method),
  add the self-test case WITH the declaration present; in the lint, the same rule for the test's shape. Then rerun over the 52 + 17.
- Also true of the tool, and not fixable by text: it cannot tell a position of today's meaning from one of C's order (an S
  position emitted as C is "restored" too). What stands for 1c is the tests, T-P and the pair probes below, not the proof.
  In the 52 files every C's-order statement on a `requires`/`ensures`/`invariant` line is under a negation or is a `?:` condition
  (paircheck's second table).

## SHOULD-FIX
**S1. A negation that the base proved and the diff reports, outside the record's list (fail closed).** `S/audit-P/probes/u1.c:4`,
`check(!(p < ga))`, `p` a parameter with `live(p)`, `ga` a `static int ga[4]`: base verifies (offsets: nothing is below the first
element), p1 `error: check`. Cause: the verifier cannot exclude that `p` lies in another block of `ga`'s complete object (the model
does not say that an array of scalars has no member blocks), so the pair falls to `rank` (`lower.cpp:8868-8889`). Record 1e names
this pair "as before this record ... not provable"; for the first element it was provable. A sentence in "What a user may notice"
(and `m8.md`), or a fact that a scalar root has no member block. Also reported now and verified on the base: `probes/fr1.c:4` (`!(a < b)`, a member of a
freed block against a member of a new one; there the cause is that the two blocks cannot be told apart, which a real allocator bears out).
**S2. 1c's `keeps` sentence has no test and no program (invariant 2), and two of its fields are not walked.** `classify_stmt_orderings`
(`lower.cpp:8926-8953`) files `keeps->when` as C and `keeps->then` as today's meaning, read only; `KeepsClause::ghosts` and
`::whole` (`vir.h:838-846`) are not walked. The implementer found no accepted form (S/t-p/keeps); I did not look further.
NOT DETERMINED whether an accepted `keeps` can hold a pointer ordering. Settles it: `check.cpp`'s rule for the parts of
`CERASTES_KEEPS`; if none can, the record should say the sentence is vacuous today, as it does for a `pure` body.

## NOTES
1. **Annotations over dead objects (older in kind, wider now).** `probes/fr1.c`: L7 `free(h); check(a < b)` with `a = &h->x`,
   `b = &h->y`, and L10 the same after a block's end: base `error: check`, p1 verifies. The one-block analogue L9
   (`a = h; b = h + 1; free(h); check(a < b)`) verifies on BOTH builds: an annotation ordering is a statement with no use of its
   operands (0065 item 7); the diff widens "one object" there as everywhere. The statement is true of the addresses; C calls the
   values indeterminate. L11 `check(!(a < b))`, a dead local's member against a new local's: verifies on both (1e, older).
   In code (L6, L8) the `lifetime` row is reported on both; at L6 p1 prints one row fewer than the base (`lifetime` without
   `pointer-comparison`; probable cause, not verified: once the failed liveness is assumed, the only live cell is the new block's).
2. **The letter of ISO C (question 2340, the owner's review).** In C23 mode p1 accepts in code, with an undecided value, pairs that
   C17 6.5.8p5 read without recursion leaves undefined: `probes/g1.c` rows 4-10, 14, 18-20 (edge), 23-27, 29 (nested), 32-34
   (elements of an array of structures), 36-37 (rows). The record says so (1b); not re-decided here.
3. `do ... while (0)`: the backstop's `once_invariant_` half (`lower.cpp:8833`) has no case (every clause is walked; unreachable).
4. The 5 `twin-exempt` header lines replaced by comments in the snapshot's tests are lane V's, no `expect:` line; not judged here.
   The `expect:` changes of Part P in existing tests are the two flips only (`git diff --diff-filter=MDR ... -- tests`):
   `ptr_spec_order_members_wrong.c` deleted (now `ptr_spec_order_members.c` + `..._reversed_wrong.c`), `ptr_arith_order_two_objects.c` loses L28.
5. Refused before lowering, so no position to file (p1, status 2): a C++ template, a member function, a reference parameter,
   `[[no_unique_address]]`, `<=>` (`x1.cpp`, `x3.cpp`, `x4.cpp`); `void *`, `restrict`, pointer casts (`y1.c`, `y3.c`, `y4.c`, `y5.c`);
   a contract written twice with two texts, C and C++, free and member function (EDG #3607: `d1.c` first run, `x2.cpp`, `x2b.cpp`);
   an ordering under `cerastes_old`, in a `pure` body or contract, a `decreases`, a count, an index (`z1.c` to `z6.c`); a
   two-pointer predicate (`z9.c`, `z10.c`, both builds); a negated ordering in a contract type's `requires` and a `!!` ordering in
   a bodiless `ensures` (first runs of `fp1.c` and `d1.c`; their outputs were overwritten by the reruns, the lines are marked
   `/* refused */` in the probes: put them back to see the refusal, as for `d1.c`'s #3607). A counted allocation of structures is refused (M8), so "a structure in a
   heap array" is reachable only as a range parameter (`g2.c` r0 to r6: siblings decided, two elements' members undecided).
6. The row `overflow: the difference q - p may not fit in long` shows in every probe that returns `q - p`, on both builds: not the diff's, and no part of a verdict above (the pair tables read `pointer-comparison` only on the user's line).
7. A program of 51 comparisons x 2 checks takes 28 to 31 s on p1 under load 75; nothing timed out.
8. `rank`: one line `function rank(r: Ref): Int` in `domain Block`, no axiom, no inhale, no trusted row (`prelude.cpp:233-237`);
   declared only when `c_order` ran (`lower.cpp:8886`). Invariant 4 holds for the diff.

## What I attacked, and the result
1. **Real runs.** `g1.c` (51 comparisons: members, edge, array member, last member, nested, array of structures, matrix rows,
   padding, loop-computed and counted-back offsets), `g2.c` (18: one heap structure, a by-value copy, a global, a `static` local):
   each comparison as `int r = <cmp>; check(r == 1)` and `check(r == 0)`; the real value from `g1_run.c`/`g2_run.c` under gcc-16 and
   clang-21 at -O0 and -O2 (all four agree; g++-16 and clang++-21 too). p1 C23: 23 decided + 12 decided, **every one the real
   value**; 28 + 6 undecided (neither check verifies); p1 C++20 on `g1.c`: the same table. `a1.c`: every out-of-range `p + k` in
   a `check`, a `requires`, an invariant draws `out-of-bounds` on both builds, so the premise "offsets in [0, len]" holds in
   annotations. `b1.c`: 20 pairs of two complete objects in code (locals, structures, globals, statics, literals, heap blocks,
   by-value parameters, a copy, parameters, one past the end): `pointer-comparison` on every line, both builds alike.
2. **A positive conjunct proved from the wider order.** Pair probes: a prover that has only C's order and a user that needs one
   block (`q - p`); exactly one of the two must report. `c1.c`/`c1.cpp` (31 `requires` forms), `e1.c`/`e1.cpp` (13 `ensures`
   forms), `d1.c`/`d1.cpp` (7 loop invariants, 4 do-once invariants, a `check`, code, declaration + definition), `h1.c` (back
   edge, `continue`, do-while, `for` step, `break`, nested loop), `lm1.c` (a lemma that widens: its body is reported; a lemma that
   needs today's meaning: its call is reported), `fp1.c`. **No pair is silent on both sides on p1**, C23 and C++20.
3. **Positions.** The same sets: `!!`, `!` left of `||`, `?:` in a `?:`, the condition against the arms, `==`/`!=`/`>`/`+`/`&`
   over an ordering, a cast, a guard `x == 0 ||`: each read as the record's 1c says, alike at the prover and at the user.
4. **Strings' trust.** By reading: `check.cpp:14278-14308, 14350-14375, 14556-14580` and `encode.cpp:36079-36160, 36285-36368`
   peel only `ReportAt`, `ToBool(BoolToInt(bool))`, `BoolToInt(bool)`, a `&&` spine and the right of `result == NULL ||`, from an
   `ensures` clause's root: a subset of what the pre-pass looks through, so every ordering they read has today's meaning.
   `unfold_condition` (`lower.cpp:12975-13075`) takes no pointer ordering. Not run as a program (the test
   `str_result_reject_double_negated_order.c` is in the snapshot; I did not run it).
5. **Function-pointer types.** `fp1.c` on p1: a type with `requires(!!(p <= q))` over a function with `requires(p <= q)`:
   `function-type` error at the conversion (L11); the reverse: the call through the type reports `precondition` (L12, L19); C over
   C with two members verifies (L13, L18). Base: `precondition` at L11, L13, L18 (its one meaning).
6. **The proof.** Reproduced below. `unorder.py` undoes only the three shapes, but see B1.

## Reproduced
- `unorder.py --test`: ok. `unorder.py S/t-p/pvpr S/base/vpr`: 2874 / 2822 identical / 52 restored / 0 failed.
- `unorder.py S/p1proof/st S/base/st`: 6216 / 6199 / 17 restored / 0 failed / 14 new; `S/p1proof-logs/st.log`: 6230 lowering,
  2014 rejection cases, 0 problems. The 14 Silicon-run files S/t-p/po are byte-identical to p1's.
- Whole tree, at 03:28Z: `unorder.py S/p1proof/vpr S/base/vpr`: **19893 programs, 19841 identical, 52 restored, 0 failed**, none
  only in one tree; the 52 are the prototype's 52 and byte-identical to them after the path rule. Caveat: the regeneration step
  ended `rc=1` with 25 files missing (all `tests/vlibc/negative/string_src_*`: the fixture hook reads only p1-wt's folder while
  the run sat in base-wt); 25 `.vpr` newer than `steps.txt` were written afterwards by a step I did not see. The refusals
  (`rejtexts`, `rejections`) had not run: **not determined** whether the refusals are the base's. Settles it: p1proof's `ALL`
  line with `cmprefusals.py`.
- T-P: the four programs on p1 in C23 and C++20 and on the base in C23: 351 rows compared with the table's columns, 0
  differences. p1's `lower.cpp` diff is the prototype's patch line for line but for line breaks (154 lines each).
- Part P's tests in the snapshot (54 files): 9 runs on p1 as their headers say, then stopped (test-mutator-H-2 runs them all; the
  machine was at load 75). **The other 99 runs are not reproduced by me.**

## Read, with the result
`lower.cpp` p1-wt 949, 8793-8973 (the whole diff), 22505-22548 (dispatch), 40055-40080 (do-once), 4345-4358, 6961-6964,
7985-8040 and 20815-20870 (the two older readers of `parent_of`: conditions against a built term, no fact), every `lvloc` site
by grep (facts name roots only: 16271 literals, 17655 globals, allocation methods; `member_lv` the one axiom); `prelude.cpp`,
`emit.cpp`, `lowered.{h,cpp}` hunks; `check.cpp:13570-13660` (one pointer type, no `void *`, no row pointer, no null constant).
The formula: same block by offset; siblings by index, strictly, off the edge; else `rank`: checked case by case against layouts
with padding, array members, nested structures, arrays of structures, matrices; `S` implies `C` for all four operators.

## Not reached
- `selftest_cases125.inc` beyond its names, headers and the two rejection cases' titles (580 lines not read line by line).
- The 99 test runs above; `str_result_reject_double_negated_order.c`; realloc; a `keeps` clause (S2); a quantifier's function
  (my `cerastes_forall` spelling was wrong: `z7.c` is a front-end error, not evidence).
- C++20 mode for `a1`, `b1`, `g2`, `h1`, `fp1`, `lm1`, `fr1`, `u1` (C23 only). The clang4 lane was not used.
- The lint's rule beyond the two mutants; `lint_mutate.py`; Part N (src/driver) is another audit's.
- The refusals of the whole tree (not run yet).
