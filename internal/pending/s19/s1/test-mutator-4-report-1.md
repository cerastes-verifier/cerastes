# test-mutator-4, report 1: Part B's drafts on build b1 (S19 session 1)

**Outcome: no STOP. No must-fail twin verifies.** All 66 drafts in `tests-b/` give their expected lines on b1 (some after the corrections below); nothing went into `tests/`. The six pins give what the plan's flip rule needs: five verify, one does not. Headers: 66 of 66 pass `--check-headers` in a copy tree (`tm4/hdr/`); positives compile with gcc and clang. Longest run 30 s (loaded box): none needs `tests/long/`.

Paths are under `S = /home/matt/Documents/cerastes/cerastes/.claude/worktrees/s19/build/s19/s1`. Lane runs `lane-runs/tm4-r1` (all drafts and the pins), `tm4-r2` (the sharpened ones), compared by `python3 tm4/check.py <run dir>`; rows by local Silicon on the kept Viper (`tm4/rows.py`, `tm4/rows/`).

## The six pins as they stand (both modes)
| pin (`forall_reject_*`) | gives now | edit |
|---|---|---|
| or_right_check, or_right_invariant, arm_check, arm_invariant, left_of_or | verified, 9 to 14 s | moves out of `negative/` |
| do_while_invariant | `invariant-entry` L18 (its `requires` has no quantifier) | deleted; `forall_do_while` and `forall_do_while_false` hold the form |

**Proposal (not done):**
```
W=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s19; S=$W/build/s19/s1
git -C $W rm tests/memory/negative/forall_reject_{or_right_check,or_right_invariant,arm_check,arm_invariant,left_of_or,do_while_invariant}.c
cp $S/tests-b/*.c $W/tests/memory/ && cp $S/tests-b/negative/*.c $W/tests/memory/negative/   # no name clashes
```
The five moved pins are `forall_{or_right_check,or_right_invariant,arm_check,arm_invariant,left_of_or}.c`: each holds the pin's program (function `run` renamed) plus more. New header of each: the draft's own (`verified`, `native-ok`, `mode: c23, c++20`, `Pins:`, `Pre-registered`), with `; flips negative/forall_reject_<name>.c (the plan's "Flips")` added at the end of its `Pins:` line. Also in that commit, comments only: `tests/memory/negative/pred_loop_reject_instance_do_while.c` L4 names the deleted pin; `tests/README.md`'s `memory/` row names `forall_reject_or_right_*` and `forall_reject_arm_*`.

## Corrections to the drafts after the first run (question 160; originals in `tm4/orig/`)
- `forall_left_of_or_pure` and twin: a `pure` body is one `return E;` (was refused `pure_function`); the twin's line L20 to L18.
- `forall_do_while` and its three twins: `n <= 100` in the `requires`: `n + 1` in `_past` also gave `overflow`, a second reason.
- `forall_or_right_invariant_past`: the read past moved from the search loop (entry, preserved, overflow, permission) to `under_or`: `out-of-bounds` + `permission` L20.
- `forall_arm_invariant_past`: `permission` added beside `out-of-bounds`, L20. One read, two rows; the base gives the same two for the unguarded invariant (run locally, both files).
- `forall_guard_reads_unframed`: gave `check`, `null-dereference`, `permission`; its `requires` now has `p != NULL` and the quantifier unguarded: `permission` alone.

## Added
- 2229: `forall_and_under_or` (check, loop invariant, do-while) and twins `_check`, `_invariant`, `_do_while`: two errors each, as designed (the claim, and `b[k]`'s bounds row that a quantifier in the guard would hide).
- Item 6 through a member: `forall_call_member_argument` and `_negative`. **The base exits 3 on it, b1 verifies**, so the `MemberAddr` walk of `fq_base_formals` is reachable.
- Item 7 in a ghost value: `forall_reject_pure_first_ghost` (nothing pinned it).
- Refused positions in one file: `forall_reject_negative_positions` (`!forall`; `!forall || g`; condition of `?:`; "exists" as `!forall(!P)`), four lines. There is no `cerastes_exists`.
- Rows under a guard with no twin: `forall_or_right_check_dangling` (`lifetime`), `_uninit` (`uninitialized`); run locally, both modes.
- Item 9's pair was already there (`do_while_pure_read`, dangling pointer).

## Table
**Positives** (all `verified`, exit 0, both modes; seconds c23 / c++20)

`do_while_pure_read` 9s/9s; `forall_and_under_or` 14s/13s; `forall_arm_check` 11s/10s; `forall_arm_invariant` 14s/11s; `forall_call_argument` 14s/13s; `forall_call_member_argument` 26s/26s; `forall_do_while` 3s local/10s; `forall_guard_reads` 12s/11s; `forall_left_of_or` 14s/12s; `forall_left_of_or_pure` 10s/9s; `forall_or_right_check` 10s/11s; `forall_or_right_invariant` 14s/13s; `forall_pure_first_loop` 23s/19s; `forall_pure_first_way` 11s/10s.

**Must-fail twins** (all exit 1 with exactly the expected lines, both modes; `negative/`)

| file | expected | s | failing Viper row (c23) |
|---|---|---|---|
| do_while_pure_read_dangling | lifetime @ L25 | 10s/9s | L79 the liveness row of `value_of` (`forall q0 .. ==> t__0 > none`), written by `once_obligations` |
| forall_and_under_or_check | check @ L19; out-of-bounds @ L19 | 26s/17s | L81 bounds of `b[k]` under `!g` alone; L84 the claim |
| forall_and_under_or_do_while | invariant-entry @ L48; out-of-bounds @ L48 | 24s/18s | L244 bounds of `b[k]` under `!g`; L247 the claim |
| forall_and_under_or_invariant | invariant-entry @ L32; out-of-bounds @ L32 | 30s/21s | L166 bounds of `b[k]` under `!g`; L168 the claim `!g ==> (forall && ..)` |
| forall_arm_check_false | check @ L18 | 21s/15s | L78 `c ==> forall` claim |
| forall_arm_check_guard | check @ L29 | 21s/15s | L141 `!c ==> forall` claim (else arm) |
| forall_arm_check_past | out-of-bounds @ L18 | 20s/15s | L73 `c ==> forall` bounds |
| forall_arm_invariant_false | invariant-preserved @ L19 | 14s/13s | L93 the one line `c ? (forall) : true` |
| forall_arm_invariant_past | out-of-bounds @ L20; permission @ L20 | 11s/14s | L91 invariant (bounds) and L102 assert (permission) under `c` |
| forall_call_argument_negative_element | precondition @ L33 | 13s/15s | L155 the call's `requires` assert |
| forall_call_argument_past | permission @ L40 | 13s/14s | L214 the call's range row `offset + len <= len(block)` |
| forall_call_member_argument_negative | precondition @ L36 | 25s/26s | L229 the call's `requires` assert |
| forall_do_while_false | invariant-entry @ L18 | 10s/10s | L71 the claim |
| forall_do_while_guard | invariant-entry @ L29 | 11s/10s | L123 `!(n == 0) ==> forall` claim |
| forall_do_while_past | permission @ L18 | 11s/10s | L69 the marked permission row (`==> acc`) |
| forall_guard_reads_range | permission @ L18 | 13s/12s | L95 the marked permission row, asked without `*p == 0` |
| forall_guard_reads_unframed | permission @ L18 | 11s/11s | L69 `perm(p.v_int) > none` (the guard's own row) |
| forall_left_of_or_caller | precondition @ L25 | 14s/13s | L118 the clause at the call |
| forall_left_of_or_invariant_false | invariant-preserved @ L43 | 14s/13s | L249 `!g ==> forall` invariant |
| forall_left_of_or_pure_wrong | postcondition @ L18 | 10s/10s | ensures of L39 `!(!result) ==> forall` |
| forall_left_of_or_right_row | division-by-zero @ L33 | 14s/13s | L168 `v_z != 0`, asked though the left side holds |
| forall_left_of_or_unframed | out-of-bounds @ L33 | 18s/15s | L164 the quantifier's bounds row, no `!g` |
| forall_or_right_check_dangling | lifetime @ L24 | 7s/5s (local) | L113 the liveness row of the elements under `!g` (`==> t__8 > none`) |
| forall_or_right_check_false | check @ L18 | 21s/15s | L78 `!g ==> forall` claim |
| forall_or_right_check_guard | check @ L29 | 20s/15s | L141 the same, second function |
| forall_or_right_check_past | out-of-bounds @ L18 | 20s/14s | L73 `!g ==> forall` bounds |
| forall_or_right_check_uninit | uninitialized @ L22 | 4s/4s (local) | L70 the flag row under `!g` (`==> ...d_int`) |
| forall_or_right_invariant_false | invariant-preserved @ L19 | 15s/13s | L93 `!g ==> forall` invariant |
| forall_or_right_invariant_missed | invariant-preserved @ L35 | 16s/13s | L178 `!(found != 0) ==> forall` invariant |
| forall_or_right_invariant_past | out-of-bounds @ L20; permission @ L20 | 16s/13s | L91 invariant (bounds) and L102 assert (permission) under `!g` |
| forall_pure_first_loop_wrong | precondition @ L27 | 25s/22s | L130 the quantified clause in the loop invariant |
| forall_pure_first_way_wrong | check @ L21 | 19s/14s | L93 the claim |

**Refusal pins** (20 files, exit 2 with exactly the expected lines, both modes, 1 s; `negative/forall_reject_*`): cast_or L17; condition_check L17; condition_invariant L18; double_not_check L17; negative_positions L25; L32; L40; L48; not_or_check L17; not_or_requires L15; or_atom L15; or_forall_check L17; or_forall_contract L15; or_instance L21; pure_first_do_while L24; pure_first_ghost L23; pure_first_global L26; pure_first_local_array L24; pure_first_parameter L24; pure_first_pointer_local L25; pure_requires_arm L15; pure_requires_left_of_or L15; pure_requires_or_right L15.

## What a mutation run would leave alive (by reading; `viper_mutate.py` not run)
- **Text only, same obligations (the lint's to hold):** `g || forall` written `!g ==> forall`; the split of a quantified `check` and do-once invariant; a quantified conjunct left out of the later do-once prior (it was just asserted).
- **`once_obligations` on the do-while measure:** no program reaches a statement row there (a measure applies a getter alone, and a getter is refused in `do ... while (0)`: probed, b1 and base). Same Viper as before; redundant, harmless.
- **The recursion guard of `fq_base_formals`** and a two-level `pure` chain: no program (Q3). Removing the walk itself fails closed (exit 3), pinned by the two `call_argument` positives.
- **Encoder refusals not held here:** a lambda left of `||` (only `tests/run_contracts/forall_decides.cpp`); in `holds_resource_call` only `reads` and a predicate instance are tried (`or_atom`, `or_instance`), not `owns`, `live`, `owns_range` and the rest, nor the depth bound. The code's comment says `check.cpp` repeats the rule with atoms and instances (not tried).
- **`check.cpp`'s mirrors of items 7 and `pure` requires:** no source program reaches them (the encoder refuses first); Q3's self-tests hold item 7's.
- The rows that are killed: the reach without memory-reading guard parts (`guard_reads_range`), 2229 (`and_under_or_*`), the right operand under the path alone (`left_of_or_right_row`), the do-once statement rows (`do_while_pure_read_dangling`, `do_while_past`).

## Open, and for you to know
- Message wording only: `!forall || g` is refused at the right line, but the text says "on the left of `||` (write ... `g || forall(...)`)", which is no way out under `!`.
- Lane: the b1 build waited for all four slots and so held up `eb3-full` for a few minutes. `-b b1` is built.
- Still queued on the lane and redundant (done locally): `tm4-r2` (1 run left), `tm4-r3` (32), `tm4-r3b` (2). `lane.md` gives me no way to stop them; they end by themselves, or edg-backend can stop them. Nothing of mine runs locally.
- Not run: `run_tests.py` on the drafts (they are not in `tests/`), `viper_mutate.py`, `check.sh`, the Viper lint on the drafts' Viper (lint-owner's). No counsel calls. No commit.
