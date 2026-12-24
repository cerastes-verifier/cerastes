# Re-read L3: the fix of Re-read L2's three points (2b89274e95..75d6253ed6, `scripts`)

`W` and `S` are as in common.md; `A` = `/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.7/build/m4.7/s6/audit-l3`. [R] = read or run this session, [I] = inferred. My role bars report files, so this text is the whole report. Time: 04:36Z to 04:51Z. No Silicon was run.

## Verdict

- **No blocking item. L2's blocking item 1 and should-fix item 2 are closed. Item 3 is closed for the file L2 gave, but one variant of it remains (should fix, below).**
- All five `A/../audit-l2/hand/*.vpr` files are now refused, each by the message meant for it. [R]
- The diff to `lint_viper.py` can only add refusals; each of its four changes narrows what is accepted. [R: read] So it opens no new hole.
- No emitted file becomes refused: 1,232 of 1,232 are clean. [R]
- `lint_viper.py` and `lint_mutate.py` in W are identical to 75d6253ed6. [R]

## Blocking

None.

## Should fix

1. **Two values can no longer share one ghost, but they can still take two ghosts of the same place, one `_pre` and one `_post`.** [R]
   - **Where:** `scripts/lint_viper.py:9781` (`ghost_per_value`), with the pattern from `ghosted_guard` (line 9762), used at line 10055. The rule only asks for different names.
   - **Files:** both start from `pred_pair_swap.vpr` with the getter guards cut to `a.v == b.v`, as in L2 item 3. The new lint says clean on both.
     - `A/hand/ghost_same_place_two_states.vpr`: the rows are `hv_0_post == hv_0_pre`, so `b` appears nowhere.
     - `A/hand/ghost_two_places_two_states.vpr`: the rows are `hv_0_post == hv_1_pre`.
   - **Why it matters:** the honest row is `hv_0_post == hv_1_post`, which Viper should fail. The first wrong row holds under a contract that says `*a == old(*a)`, the second under `*a == old(*b)`. The wrong guard would then pass. [I: not run through Silicon]
   - **Reach:** the same as L2's item 3. It needs two wrong places in one emitted file, and the lint before this fix accepted both files too.
   - **Fix, tried** in `A/fix/scripts/lint_viper.py` (`diff` it against `A/new/scripts/lint_viper.py`): the value `p_x__<k>.v` takes only `hv_<k>_pre` or `hv_<k>_post`, and all ghosts of one row have the same state.
     - `src/vir/lower.cpp` (`ghost_name`, about line 13730) writes exactly these names. In the emitted files, all 342 ghosts matched by these patterns name their own place, with no mixed state.
     - The copy refuses both files, and all 474 files the diff can affect stay clean.
     - It needs a test and a mutation class. `pair-guard-ghost` only writes one ghost everywhere.
   - **Left over even with that fix:** a cut guard whose rows use the right places, both in the other state (`_pre` for `_post`), is accepted.

## The five questions

- **(1) The plain instance beside a place.** The place's own pointer is refused. `plain_args` (line 9398) is slightly wider than what the emitter can write.
  - I added a unit over the place's own pointer, with its liveness, to all 41 `requires` and `ensures` lists with a place instance in the `pred_pair_swap` and `place_instance` files. All 41 are refused by the new message. [R]
  - `res` in a method without that result, a local, an `exm_` name and a depth-1 link are refused. A parenthesized argument is refused by older rules. [R]
  - A name that is both a formal and a cell is subtracted, so it is refused. [R]
  - **Accepted:** a formal of another type, `P_nodes__1(amt_0)` with `amt_0: Perm`. Viper's type check should refuse it. [I]
  - **Dead entry:** `null` in `plain_args`. `lint_predicates` refuses `P(null)` in a clause anyway. [R]
  - **Not every infeasible list is refused.** An alias by another clause is accepted: `p_m__1 == p_a__0`, or the same over `block_of` or `lvloc(...)`, on its own line or inside the clause (`A/hand/alias*.vpr`). This is the same class as `requires false`, which is accepted too and which L2 recorded as older. I found no reason for the encoder to write such a clause itself. [I: `encode.cpp` not read] I would not ask the lint for it.
- **(2) The counted leak rows: closed.** On both rows of `pair22_two_nulls` I tried 10 changes to the map entry: [R]
  - a wrong or empty category, a wrong or unknown id, no entry, a second entry before or after the good one, the good entry twice, and another message.
  - All 20 are refused. The counted rows at a loop's back edge also refuse a wrong category (24 of 24, 6 files).
- **(3) One ghost per value.** Two values cannot share one ghost. A value named twice is one group with a back-reference, so it is held to one ghost. A third place is refused earlier (at most two cells), and the comparison would cover three groups. What remains is item 1. [R]
- **(4) `EMPTY_IF_RE`: nothing emitted changes its verdict.** Over all 20,734 files of `S/l2/st` and `S/l2/vpr`, 26,433 lines match the old pattern, and none is judged differently by the new one. [R]
- **(5) No emitted file becomes refused.** I linted all 474 files the diff can affect (a place instance, a counted leak row, or a ghost in a file with a place), plus every file the briefing names: [R]
  - 979 `pred_*` files, and the `place` files
  - `pair22` 21, `place_instance` 16, `seqb_pair` 8, `predbody` 16, `partc_pair` 6
  - The other files were not linted. The diff's rules do not reach them. [I: from the code]

## The tests are not vacuous [R]

| Mutation class | Accepted by the lint before the fix | Accepted by the new lint |
|---|---|---|
| `pair-leak-category` | 40 of 40 | 0 |
| `pair-cell-row-apart` | 9 of 9 | 0 |
| `pair-guard-ghost` | 4 of 4 | 0 |
| `place-second-instance`, the new variant with liveness | 3 of 40 | 0 |

- `InstanceListTests`: 17 tests OK.
- `PairClassTests` and `PlaceClassTests`: 5 tests OK in 210 s. A first try of `PairClassTests` alone hit my own 115 s limit and gave no result.

## Notes

2. **Older, not from this diff:** `f__wf` guard rows are counted by the guard's text only, not by state or prior. In `pred_pair_swap`, row 687 replaced by a copy of row 688, or row 689 by a copy of row 686, is accepted by both lints. One occurrence's check is then replaced by a copy made under another prior. [R]

## Not run, not determined

- **Not run:** the full `test_lint_viper.py` and `test_lint_mutate.py`, the token-level check (I called `lint_vpr` in process), `check.sh`, Silicon.
- **Not determined:** whether Viper proves the wrong rows of item 1. One Silicon run of a swap whose contract says `*a == old(*a)`, with the cut guard and the `hv_0_post == hv_0_pre` row, would settle it.

I wrote only under `A`. None of my processes is left. [R: `ps`]

