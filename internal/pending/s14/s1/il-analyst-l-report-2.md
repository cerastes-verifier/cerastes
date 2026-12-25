# S14 s1, il-analyst-L, report 2: table T-J (where jumps leave a loop in the lowering)

**Outcome: as expected.** `break` is `goto l_brk__<id>`, `continue` is `goto l_cont__<id>` (before the back-edge rows), `return` inside any loop is
value in place, `goto l_ret__<k>`, rows in a landing outside every loop (record 0038 item 7a). **The landing is a place where `L`'s state is back** after a
`return` from a loop inside `L` (0038 item 7a: the out-edge of each loop left joins what that loop framed out; the store is unchanged). So item 1 need not exclude an inner `return`.
Line numbers are `src/vir/lower.cpp` of the worktree with Commit Q (lines above 10795 are 2 lower than at `97d618213d`). [R] unless marked.

## Where jumps and back edges are lowered
| Thing | Function, line |
|---|---|
| `break` | `stmt()` 23027-23030: `leave_to(jump_depth)` (scope exits of blocks inside the target), `goto l_brk__<id>` |
| `continue` | `stmt()` 23031-23034: the same, `goto l_cont__<id>`; the label is emitted in `loop()` 31089-31092, before the `for` step and the back-edge rows |
| `goto` | 23035-23038 (item 1 excludes a function with one) |
| `jump_depth` of a loop | `loop()` 29036; `do{}while(0)` returns at 29037-29041 before `loop_stack_.push_back` (29060): it is not on `loop_stack_` |
| `switch` | `switch_stmt` (not on `loop_stack_`; its `break` targets the switch) |
| `return` | `ret()` 23504; value and result assignment up to 23528; `after_value` 23529; rows 23530-23576; no loop: `goto l_end` 23578-23581; in a loop: rows moved to `fn_.landings` 23583-23586 |
| landings emitted | method epilogue 35396-35406 (`goto l_end`, then per `k`: `label l_ret__k`, rows, `goto l_end`); `label l_end` 35409; `leak_row` 35414 |
| loop entry rows | `loop()` 31011-31032 (`loop_unit_rows(LoopEntry)` 31019) |
| invariants / measure | unit invariant 30821; `w.decreases` 30910, 30941; `decreases_instance` 30958 |
| top of body | `loop()` from 31043; top test `goto l_brk` 31062-31072; `stmt(body)` 31088; step 31093-31096 |
| back edge: fold on demand + rows | `loop()` 31274-31292 (`loop_unit_rows(LoopEdge)` 31285; framings 31288) |
| back edge: leak rows | token `forperm` 31293-31303; `predicate_leak_rows` 31304-31311 (function at 25199) |
| after the loop | `out.push_back(w)` 31325, `wsplits`, `bsplits_post`, `label l_brk__<id>` 31336 (only `do`, top test or a `break`), splits; `loop_stack_.pop_back()` 31356 |

## Which rows of a `return` are in its own text
- **Per `return`** (in place outside loops; in its landing inside loops): value evaluation and result assignment (always in place, before the `goto`),
  then scope exits (`scope_end`), `noreturn` or result well-formedness, `postconditions` (25863: literal, atom, range, block returns, `instance_returns` 11306
  with `separation_rows`, `instance_rows`, the fold on demand), and `leak_row` only for a dispatcher (23575).
- **Shared:** the leak rows of every other function stand once, after `label l_end` (35414). Fall-through end rows stand before the landings.
- A `return` in the body of a loop, of a nested loop: the same text, both as landings; the nesting depth changes nothing in the text.

## Evidence from the base Viper (`$S/base0/vpr/tests/memory/`, built from `97d618213d`)
- `loop_return_frame_nested.c.c23.vpr`: inner `while` 53; `res := v_i__2 + v_j__3` 62, `goto l_ret__1` 63; `res := 0` 71 (the return after the loops, in place, `goto l_end` 83);
  `label l_ret__1` 86 with its rows, `goto l_end` 98; `label l_end` 99; the shared `assert forperm t` 100.
- `negative/own_list_loop_return_two_deep_leak.c.c23.vpr`: inner predicate loop 115 (invariants 117, `goto l_brk__2` 122), `goto l_ret__1` 152, back-edge rows 175-176, `label l_brk__2` 178,
  outer back-edge rows 190-191, `goto l_end` 193, `label l_ret__1` 194 **empty** (`goto l_end` 195: a landing with no end rows), `label l_end` 196, leak rows 197-198.
- `negative/own_list_loop_break_open_leak.c.c23.vpr`: `break` is `goto l_brk__2` 179 inside the body (170 is the top test), back-edge rows 228-229, `label l_brk__2` 231.

## Insertion points (the plan of Part K; item numbers of the plan's section 2)
1. **Ghost resets (item 2):** `null` at the method's start; at the top of the body of each enclosing loop: `loop()` at 31043, before the `wats` assigns.
2. **Entry (item 3):** after the `entry` statements are appended (31028-31030), before `label array_label` (31033): `w_h := v`, `package`. **Invariant:** after the unit invariants and framings, before `w.decreases` is filled (30821 to 30910).
3. **Body start (item 4; item 10's unfolds):** `w_p := v` first in `w.then_body` (31043); Part C's unfolds after it, before the test (31062).
4. **Back edge (item 5):** after 31292 (`framings.clear()`, closing the `pred_loop` block), before the leak rows at 31293: the fold on demand already ran (31285), then blocks, rows, `if (v != w_p) package`.
5. **Back-edge leak rows (item 6):** beside 31293-31311. **Finding:** those rows exist only under `heap_ && (loop_may_allocate(s) || !wbs.empty() || pred_loop)` / `(loop_may_allocate(s) || pred_loop)`; the wand rows and backstops of a loop that encloses `L` must not hang on that condition (an ordinary enclosing loop has neither block) [I: whether such an enclosing loop can hold a walk at run time is for `kept_walk`/T-K].
6. **K1 row and backstops at function ends (item 6):** `predicate_leak_rows` (25199) / `leak_row` (25183; dispatcher 23575, 35387; `noreturn` returns early at 25185).
7. **After the loop (items 5, 7):** `w_c := v` after `label l_brk__<id>` (31336; where no label is written, after `out.push_back(w)` 31325 and its splits); the `GiveBack` statement itself is a VIR statement lowered in `stmt()` (22858).
8. **`break` of `L` (item 5):** case `Break` 23027: `s.kept_actions` (interface-notes section 2) before `leave_to`. **`break`/`continue` of an outer construct:** the same case, `GiveBack` entries.
9. **`return` (items 5, 7):** `ret()`: the innermost walk's `Step` in place just before `after_value` (23529); every other `kept_actions` entry right after it (so it is moved to the landing with the rows, before the scope exits). Outside a loop, all stand there before the rows. `continue` of `L` needs nothing (31091 lands before the back edge rows).

## Two points that need a decision before Part K (lint rule of 0038 item 9a; lint-owner and orchestrator)
- **9a(4)** lets a landing hold `assert`, `exhale`, `t__`/`out_`/`exm_` assignments, guarded `if`s of asserts, the fold-on-demand block and the null fold. The step and give-back add `package`, `apply`, `w_c := v` and `if (v != w_p) { package }` / `if (perm(W) > none) {...}`: the rule and its text need the new kinds (record 0077 item 13).
- **9a(5)** wants one C position for all rows of a landing. Item 5's K1 rows are placed at the body's closing brace and item 7's rows say "after the loop at line N": in a landing they must take the `return`'s position (my default: the position of the jump for step and give-back rows at a jump), or the lint rule changes.

## Not covered
`goto`, `do ... while` (item 1 excludes both). `exit()`-like calls: no rows at the call today, so none are added [I].
