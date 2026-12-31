# il-analyst-D report 2: the cap of question 2267 (b) is in the worktree and frozen as e2

`W` = the worktree, `S` = `W/build/s20/s2`, `D` = `S/il-analyst-D`.

## Decision for you: record 0085 item 6, fourth bullet, needs one change of words
The record says the leaves that "**would get the line** at `i`" are counted (the briefing too). The code counts the leaves the loop **stores** at `i`, whether or not each would get the line (your message's words: "of which the loop stores more than three leaves at the index").
- **The record's words end a right program in exit 3 [R].** `D/c/capped_nest.c`: an outer loop writes `v[0].d` and holds a loop that stores `v[i].a`, `.b`, `.c`, `.d`. By lines, the outer loop has three (`d` is out), the inner loop four, so none. That text (`D/c/nest.literal.vpr`: e1's text with the inner loop's four element lines removed): `Silicon found 3 errors`, "Loop invariant .. might not be preserved" for `a`, `b`, `c` (`D/sil/nest.literal.out`).
- By stores it cannot happen: an inner loop stores a part of what its enclosing loop stores, so a row the cap takes from the inner loop it takes from the outer one too. e2 gives that program no `li_` line.
- **Where the two differ:** only when four or more leaves of a field are stored at `i` and one of them would get no line (a second index or a constant one, a call). Record: the other three keep theirs. Code: none.
- Suggested words: "**at most three** leaves of the leaf's Viper field of `v` are stored by the loop at `i`, whether or not each would get the line (counted by lines, an outer loop can keep a line that a loop inside it loses)".

## What was built [R]
- `lower.cpp`: `LoopIndexWalk::at_index` (every index the loop stores the leaf at); `loop_below_invariants` collects, counts per (range atom, else object; Viper field; index), then emits in the old order; `loop_below_leaf_cap {3U}` with the measurement and the question. A ghost and its `i0 <= i` come only from `ghost_of` at emission, so none exists without a row.
- `selftest_cases122.inc`, five cases, each run by direct Silicon (12 to 16 s with 2 elements; no text-only case needed):

| case | outcome |
|---|---|
| `loop_below_four_leaves` | one error at the `check` of `v[0].a`; no `li_` |
| `loop_below_three_leaves` (three of four stored) | verified; 3 lines on `v_int` |
| `loop_below_cap_by_field` (4 `int` + 1 `long`) | the `long` check holds, one error at the `int` one; 1 line, on `v_long` |
| `loop_below_capped_nest` | one error at the `check` (a false alarm, pinned); no `li_` |
| `loop_below_two_arrays` (2 + 2 `int` at one index) | verified; 4 lines |

- Build rc 0; self-test **6251** cases, 2012 rejections, **0 problems**; `format.sh --check` clean.
- Against e1's self-test texts only the five new files differ.
- `refs/tmp/s20-s2-e2` = d1d327d5f8; `S/frozen/e2` ready, checkout `S/e2-wt`.
- **e1 against e2** (`D/cmp.lst`: the 21 programs of `orch/changed.lst` and the `loop_below_*` tests under `c3-wt`, both modes): 42 of 42 `.vpr` and their maps byte-identical.

## Not run
Lint, `run_tests.py`, time measurements, whole-tree regeneration and refusals, lane. No `tests/` program for the nest (not my file): `D/c/capped_nest.c` could be one. No counsel call. No process of mine is left.
