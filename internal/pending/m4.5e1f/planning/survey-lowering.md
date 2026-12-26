# The lowering survey (Explore, Opus, read-only; 2026-12-26)

The agent's report, verbatim. Line numbers are `main`'s at `437e6667b9`.

Paths: **L** = `/home/matt/Documents/cerastes/cerastes/src/vir/lower.cpp`. **EMIT** = `/home/matt/Documents/cerastes/cerastes/src/viper/emit.cpp`. **LH** = `/home/matt/Documents/cerastes/cerastes/src/vir/lowered.h`. **ST** = `/home/matt/Documents/cerastes/cerastes/src/viper/`. **LINT** = `/home/matt/Documents/cerastes/cerastes/scripts/lint_viper.py`. All claims are "read" unless tagged "inferred".

## 1. The function

It is `call_atoms`, L:19478-21011, called only from `call` (L:21108-21797) at L:21189.

**Terms**
- `full`: the item list of one full expression (L:843-862).
- `obl`: appends one obligation (L:3735-3758).
- `adep`: joined dependencies of the arguments (L:19493-19497).
- `pre.ex`: the exact set of fixed points completed before the call (L:21139-21147).
- `bind`: see item 3.

**Stages in order**

| Stage | Lines |
|---|---|
| lend/hold `assert false` rows (read-only block, literal) | 19787-19861 |
| per atom: bind root, string ghost length, count, offset | 19862-19919 |
| array parts appended to `ss` as synthetic ranges, after index `n` | 19920-19961 |
| "1." per-atom rows | 20084-20145 |
| "2." and "2b." separation | 20167-20316 |
| "3." and "3b." case splits | 20317-20420 |
| "4." amounts (helpers from 20421) | 20496-20645 |
| `none < amount`, `amount < write` for every atom | 20646-20651 |
| "4b." marked rows, flags, type range | 20652-20883 |
| "5." sums per cell, liveness sum | 20884-20967 |
| string terminator rows | 20968-21009 |

After it, `call` writes block and instance rows (21191-21192), pointer uses, then value preconditions (21275-21346). The Viper call is an `Effect` pushed at 21789 and printed by `emit_full` at L:22837-22846.

**Rows per range atom**

| Row | `owns_range` | `reads_range` |
|---|---|---|
| shape (not for a whole global array or a part) | 20092-20095 | same |
| first slot, one per leaf | none | 20096-20108 |
| liveness (not for a part) | 20109-20112 | same |
| amount binding | 20525-20557, liveness only | 20525-20557 |
| the two amount bounds | 20649-20650 | same |
| length facts (structure, row, matrix elements) | 20667-20702 | same |
| marked rows, value then flag, per leaf | 20789-20808, at `write` | same, at the amount plus sums |
| flags (`uninitialized`), then type range | 20811-20881 | same |

**Order D** is expressible inside `call_atoms` alone. The owns marked rows need only root, offset, count, guard and leaves; `marked_amount` is null for them (20706). Two choices for the plan:
- For aggregate elements the length facts stand before the marked rows today; decide whether they move too.
- The parts of `owns(*p)` and `owns(g)` are also `owns_part` but have no shape row.

## 2. First-slot stand-ins

| Site | Stand-in | 238 possible? | In `call_atoms`? |
|---|---|---|---|
| `reads_range`, L:20527-20553: offsets, whole `reads` of a global array (count N, 19893), string buffers | first cell of every leaf | yes | yes |
| literal lends, L:20505, 20527, 19534-19553 | **liveness cell only**; `least` is skipped | yes if a callee kept part of an element (inferred) | yes |
| array parts of a `reads` site, L:20608-20633, structure globals' array leaves included | first cell of every leaf | yes | yes |
| first-slot rows, L:20096-20108 | tests only for `none` | no | yes |
| `array_copy_stmt`, L:8396-8404 | min of slot 0's two permissions, used at all N | yes | no (8366) |
| loop heap array parts, L:32130-32133; slot from `heap_arr_first`, 33280-33283; rows 32160-32176 and 32894-32909 | `perm` of slot 0 | yes (inferred) | no (`loop`) |
| loop array places, `ap_perm` L:27896-27919 | none: `write` or the const share | no | no |
| loop range places, `range_row_amount` L:28097-28143 | none: the atom's own ghost amount | not from a first slot; a kept slot still fails the entry row (inferred) | no |
| returns, `range_returns` L:26391; `ens_amount` L:13419-13430 | none: ghost formal or output amount | no | no |
| `owns(g)`, written loop arrays (L:30282-30290) | none: `write` | no | first only |
| string length row, L:19745-19750 | `wildcard` | no | yes |
| held read-only group before a call, L:19431-19472 | fixed share | no | no |

## 3. Locals, statements, map

- **`bind`** is a lambda, L:19522-19529: `new_temp` (L:21991-21996, name `t__N`), an `obl` with condition `true`, then `assign` into that item's `stmts`. `Bind` is only a template parameter of `literal_lend_cap` (L:14488).
- **Declarations:** `fn_.temps` is appended after variables, flags and snapshots (L:37242-37257) and printed at the method top (EMIT:561-564).
- **Never-assigned locals:** I found none.
  - A C declaration without initializer is assigned a dummy (L:3704-3708).
  - Output amounts are call targets (L:21490-21493).
  - Nearest precedent: snapshots assigned only under an `if` (L:32046-32050, 30546-30553).
- **Enum:** LH:244-265. Assign, Assert, Call, If, While, Goto, Label, Block, Comment, FieldAssign, Exhale, CaseSplit, Fold, Unfold, Package, Apply. Nothing emits `inhale` or `assume`.
- **Trailing comments:** no facility on a statement line. They exist only on method heads (EMIT:510-514), type clauses (521-532) and function results (614-617). `Comment` prints its own line (450-452).
- **Map:** keyed by printed line (EMIT:214-238). A statement without checks gets no row, as `Exhale` and `FieldAssign` do (364-369). An error on an unmapped line becomes a driver failure (`/home/matt/Documents/cerastes/cerastes/src/driver/report.cpp:183`). `Inhale might fail.` is already recognised (`/home/matt/Documents/cerastes/cerastes/src/driver/silicon_output.cpp:26`).
- **`lowered.cpp`** validates expressions only; it has no statement validation.

**Everything that looks at `LStmt::Kind`**

| Place | Effect of a new kind |
|---|---|
| EMIT:294-456, the only `switch` | no `default`; `-Wall -Wextra -Werror` (`/home/matt/Documents/cerastes/cerastes/CMakeLists.txt:29`) makes an omission a build error (inferred) |
| EMIT:431 | `package` scripts allow only fold, unfold, apply |
| L:2691, 29828, 33179 | test for Call or CaseSplit only; harmless |

Kind-blind walkers, all safe if the condition sits in `expr`: `poison_in` L:1063, `each_check` L:25052 (skips empty ids), `lstmts_mention` L:38956.

## 4. Self-test

- **The first-slot row's text is pinned nowhere:** `== none) || (perm` has 0 hits in ST. I found no pin of the first-slot minimum either.
- **Amount text pinned today** is the liveness form in `selftest_cases74.inc` (`mc_lend_*`): 6 lines spell `t__N :=`. Example, line 420: `"t__2 := perm(lvloc(block_of(t__0)).lv) - (...)"`.
- **Temporary numbers are pinned** in `selftest_cases43.inc` lines 3109, 3226, 3227, 4667, 4710, 4862. Example, 3226: `"... + t__4))) ? t__7 : none", 2U`. New locals taken from `new_temp` would renumber these.
- **`rngc_` cases:** 55, all in `selftest_cases30.inc`. They pin the row index, not the text. `fail_only(cat, loc, count, index)` counts same-category map rows in line order.

| Case | Today | Expected change (inferred) |
|---|---|---|
| `rngc_negative_count` (2744), `rngc_null_zero` (2749) | 8 rows, index 0 | order D: index 2 |
| `rngc_fwd_one_more` (2990) | indexes 0 and 4 | order D: index 0 only |
| `e2c3b2_recursion_past_fail` (`selftest_cases43.inc`) | indexes 0 and 4 | order D: index 0 only |
| `rngc_reads_meet_kept` (3281) | index 10 fails | minimum: verifies |
| `rngc_reads_meet_kept_local` (3296) | index 10 fails | minimum: fails later, at the scope exit |

`fail_only("permission"` is also common in cases 36 (33), 37 (32), 38 (29) and 43 (45); I did not check each for order sensitivity.

**The two floors** are `VIR_CASES_MIN=5497` and `VIR_REJECTIONS_MIN=1717`, `/home/matt/Documents/cerastes/cerastes/scripts/check.sh:210-211`. The tool's summary line must state at least those numbers (216-225), and the harness must pass exactly the stated case count (228).

## 5. S15

The branch is at `9604346b7e` (Part G1) and its worktree has no uncommitted change. `main` has no `src/` or `scripts/` change since the merge base. `emit.cpp`, `lowered.h` and `lowered.cpp` have no hunks. Plan = `/home/matt/Documents/cerastes/cerastes/.claude/plans/s15-const-objects.md`.

| Function | Edited by S15 | Planned later | Needed by e1f |
|---|---|---|---|
| `call_atoms`, lend/hold rows (19828-19856) | **yes** (3 hunks) | not named | no |
| `call_atoms`, per-atom rows, amounts, marked rows | no | likely: Part M, item 10, session 5 (inferred) | **yes** |
| `call_atoms`, string block | no | likely: Part S, item 12, session 4 (inferred) | no |
| `held_group_call_rows` | yes | item 6 (every leaf's rows before a call) | no |
| `held_groups` (read by `own_live_perm`) | yes | item 6 (one group per leaf) | no edit |
| `read_only_group_rows` | yes | items 5 to 7 | no |
| `program_start_method` | yes | item 6 | no |
| `literal_returns`, `held_keys` | yes | item 6 | no |
| `inv_deref`, `contract_read`, `wf_method` | yes | item 6 | no |
| `array_leaf_start_rows`, `agg_array_start_rows`, `matrix_start_rows` | no | items 6, 7 (sessions 2, 3) | no |
| `elem_leaf_perm`, `row_perm`, `mat_perm` | no | item 7, session 3 | no |
| `range_perm`, `ap_perm`, `scope_exit`, `array_scope_exit` | already in `main` (session 1) | not named | `range_perm`'s shapes only |
| `array_copy_stmt` | no | possibly Part M (inferred) | only if the copy is fixed too |
| `check.cpp`: `ro_k1`, `ro_walk`, `ro_owns_param` and new `ro_*` helpers | yes | item 6 | no |
| `vir.h`: comment on `Global::read_only` | yes | not named | no |

**The amounts loop and the per-atom rows are not touched by S15 today.** S15 does edit the same function about 230 lines above them. Part G2 of its session 2 is still uncommitted.

## 6. Silent traps

- **Amounts read back:** `amounts` goes only into the call's arguments (L:21370-21373). `less_kept_statics` compares atom indexes, not amounts (L:14754-14786). `gives_back_reads` reads the contract only (L:15065). Return rows use formals.
- **Expression contexts:** `call_atoms` only fills statement items. A call in a guarded operand, contract, invariant or pure loop condition is an internal error (L:21117-21120, 36061-36070). `pure` applications use `wildcard` (L:37394-37403). A call therefore cannot land in a Viper function, invariant or `old` (inferred).
- **Dispatchers** lower ordinary calls, so they get these rows; `each_check` only relabels them (L:25080-25103).
- **Emitted twice on a path?** I found no case.
  - Loop conditions with a call are written once, at the top or the end of the body (L:32849-32893), and the step once.
  - `&&`, `||` and `?:` arms are lowered separately (L:22267, 22314-22315).
  - Backward `goto` is refused.
  - This matters: two inhales on one never-assigned `m` in one path could contradict each other and hide errors. A lint rule should require one definition per name.
- **Calls in loops:** Viper does not havoc `m` at the loop head, since nothing assigns it. That is sound while no fact on `m` precedes the loop and no invariant names it (inferred).
- **BASE placement:** when the exact sets form no chain, rows use the smaller set (L:22596-22615), so another call may stand between the inhale and this call. The definition stays sound, but the amount may be stale, as today (inferred).

## Surprises

1. **One witness slot is not enough for every leaf.** Row and matrix leaves have 2 or 3 binders (`RLeaf::count`, `count2`, L:3478-3502; `range_perm`, L:6413-6448). They need witnesses for `j` and `l` too, and the bound must quantify over all binders.
2. **The token table refuses `inhale` outright, tagged or not.** It is absent from `/home/matt/Documents/cerastes/cerastes/scripts/viper_tokens/allowed.txt`. `/home/matt/Documents/cerastes/cerastes/scripts/test_viper_tokens.py` pins that at 614 and 758, and the keyword count at 607.
3. **The lint pins the first-slot amount.** `_min_leaves` (LINT:3338) refuses a `Perm` local as a leaf. `_range_amount_inner`, `_struct_range_minimum_ok` and `_site_amount_inner` (3361-3505) require the first slot's permissions.
4. **The lint refuses an `inhale` through a local tied to a read-only block** (rule RO4, LINT:24573-24575). Passing a `const` array to a `reads_range` would trip it (inferred).
5. **Offset calls:** the lint checks rows between the shape row and the call (LINT:15440-15454). Under order D the owns marked rows fall outside that window, so they lose the check silently (inferred).
6. **Literal lends are not covered by the planned fix**, because they never compute `least`.
7. **The same limit exists outside calls**, in `array_copy_stmt` and the loop's heap array parts.
8. **Naming precedent:** `b__N` and `bl__N` have their own counters so that `t__N` is not renumbered (L:2766-2769, 21040, 21083).
