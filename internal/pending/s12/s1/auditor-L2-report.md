# Re-read of Audit L's fix (S12 session 1): auditor-L2 report

Audited: `git diff refs/tmp/s12-s1-L1 refs/tmp/s12-s1-L2 -- scripts` (lint in `S/audit-L2-wt/scripts`, f8a4dec7; before the fix `S/audit-L1-wt/scripts`, eff60f04; base `S/base-wt/scripts`).
`A` = `S/auditor-L2`. Texts: `S/frozen/new1/cerastes verify --std=c23 --keep-vpr` (20 `cerastes verify` runs and 6 direct Silicon runs, one at a time, memrun). Lints in process (`lint_vpr`, no token check). [R] run here, [I] inferred.

## Verdict: PASS for the fix (nothing blocking against its diff). It closes F1 and every listed neighbour and admits nothing new (the change only narrows a waiver).
## Beside it: one fail-closed finding the fix causes (G1), two fail-closed ones it does not (G2, G3), one unsound lint hole of F1's family that is on main too (N1).

### 1. F1 and its neighbours: closed [R]
Each program verifies (rc 0); its unmutated text is clean under both lints (p10: G2 below); the block-end exit dropped (`A/mut.py`, table `A/m/TABLE.txt`) is refused by the fixed lint, "is not exhaled before this `goto l_end`":
F1's own mutant (:85; text regenerated with frozen/new1 too), `for`+`if` p01, `do`+`if` p02, array directly in a `for` body p03 and a `do` body p04, nested `if` p05, two arrays p06 (each, and both), loop of depth 2 p07,
`[[noreturn]]` p09 (ends in `assert false`): all 0 problems before the fix, refused after. `void` p08 and a `return` after the loop p10b: refused before and after. A `return` outside a loop inside the
array's block p10: before the fix only G2's lines, after it the exit too. Also p01 with only the liveness exhale dropped, or guarded: clean before, refused after. Landing exits dropped: refused before and after.
The waiver that stays (array at the method's top level, fall-through ending in `assert false`) I could not break [I]: there the dropped exit makes the array in scope at each later landing jump, which then asks for it.

### 2. Correct texts refused
- **G1, fail closed, caused by the fix [R].** `lint_viper.py:10076` (`left_before`: an exit followed by ANY `goto` of its own Viper block is not a block-end exit) with `:10097`. A plain C block ends inside a Viper block, so its
  exit is followed by the jump of a later unconditional `return`/`continue`. Verified programs, real texts, clean before the fix, refused after: `A/p/p12_plain_block_return.c` (:92), `p13_plain_block_return_tail.c` (:95; a `return 0`
  after the loop does not help: the emitter ends every value function in `assert false`), `p14_plain_block_continue.c` (:94), `p15_plain_block_body_return.c` (:87). The `void` twin p16 was refused before the fix as well
  (:88), so the root is Part L's `left_before`; the fix widens it to value functions. Base emitter + base lint: all clean. Their mutants in the table are refused only because the unmutated text is: no evidence of closure.
- **G2, fail closed, NOT the fix's (same before and after) [R].** `lint_viper.py:15154` (`bound_row_guard_problem`, base rule, untouched): the lifetime rows of a landing stand outside the `if` that binds the array.
  `while (i < 3) { if (i == 2) { struct pt a[2]; a[0].x = 2; return a[0].x; } i++; }` (`A/p/p11_uncond_return.c`, verified) and `p10_return_outside.c`: 4 problems each (:91-94, :131-134). Base emitter + base lint: clean. In no report so far.
- **G3, fail closed, NOT the fix's [R].** `A/p/p17_switch.c` (arrays of structures in the braced cases of a `switch` in a loop, verified): the case's exit is followed by `goto l_brk__2`, so `:10100` reads both arrays as in scope
  at the landing jump: 2 problems before the fix (:143), 4 after (:140 too, G1's reason). Base pair: clean.
- `S/new-tests/vpr` (90): 88 clean, 2 refused, both `loop_return_frame_freed_in_loop.c` for the known older reason. Nothing else.
None of the present texts has G1 to G3's shapes (the 88 [R]; the 113 changed programs by lint-owner report 4, not rerun), so check.sh is not red today; the first such test will fail its lint stage.

### 3. The fixture and its twin [R]
`A/p3.py`: `ReturnLandingTests` of L2 with L2's lint: 9 OK. With L1's lint and L2's tests and fixture: 1 failure, `test_the_scope_exits_of_an_array_of_structures` (`('is not exhaled before this `goto l_end`', [])`: the new twin linted clean).
The fixture `.vpr` is byte for byte what frozen/new1 emits for its `.c` in c++20 (diff: 0 lines). Missing: no fixture pins the admit side (G1's shape), which is why G1 was not seen.

### N1. unsound (shown), on main too, not caused and not touched by the fix: the scope exit at a `break` is read by no rule
`A/p/p19_break_one_tail.c` (a pointer into the array kept past a `break`, read after the loop; a `return` in the loop): `cerastes verify` rc 1, permission error at line 26: correct. The exit before `goto l_brk__1` dropped
(`A/b/p19_break_one_tail.x74-83.vpr`): fixed lint 0 problems (before the fix 0 too); **Silicon "finished verification successfully"**. The rule asks only for a block-level exit; the break's exit stands in a nested block.
Main: `A/p/p21_break_main.c` (no `return` in the loop, no landing), base emitter's text with the same drop `A/bb/p21_break_main.x74-83.vpr`: base lint 0 problems, Silicon verifies (unmutated: 1 error at the read).
The base lint refuses p19's old-shape twin only wholesale (its known over-refusal: it refuses the unmutated text too), so this is no weakening by S12: a missing rule for `goto l_brk__k` (and, [I] not run, `l_cont__k`, where the
loop's invariant drops the cells anyway). The lowering is right; the lint would not see it go wrong.

## Not checked
c++20 mode (only F1's text and the fixture); `test_lint_mutate.py`, the battery, the token-level check, the full `test_lint_viper.py` (only its 9 landing tests); the map files of the probes beyond the lint's own reading;
G1 to G3 under Silicon beyond `cerastes verify`'s verdict; a mend for G1 (a jump of the block after the exit with no label behind it means the block's end is dead; not tried); F2 to F4 of Audit L (by instruction).
