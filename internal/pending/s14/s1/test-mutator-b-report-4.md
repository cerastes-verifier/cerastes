# test-mutator-b, report 4: the block-site limit, and K moved into $W (S14 session 1)

**Outcome: 89 K drafts are in `$W/tests/memory/` (88 new, 1 overwritten); the eight slow ones stay in `test-mutator/K/`. `run_tests.py --check-headers`: 13610 of 13610 ok, 0 orphan goldens [R]. No run through `run_tests.py`.**

## The block-site limit
- **Today without a walk: the same limit, and no test pins it.** [R] Probe `test-mutator-b/bs/memory/call_site.c` on `frozen/base0` (c23, c++20): a function with `h != NULL && cerastes_owns_block(h)` that calls a list-taking-and-returning function ends `permission` "returns without owning the whole allocation `h` points to" at its closing brace. It verifies with `CERASTES_UNFOLD(cerastes_owns_block(h));` after the call (`call_site_unfold.c`), and also with any later dereference of `h` (`call_site_read.c`). I found no existing test of the form (searched `tests/` and the doc examples for a plain block-site `ensures` over a node type) [R: the search; "none" is as good as it].
- New, and run on il-analyst-l-b's first build (c23, c++20; 7 to 11 s): `negative/own_walk_limit_block_site_contract.c` (`permission` at the closing brace), `own_walk_block_site_contract_unfold.c` (its twin, verified), `own_walk_block_site_contract_list.c` (verified; `twin-exempt:` naming the pin, which can name one twin).

## Moved
Every file of `test-mutator/K/tests/memory/**` but: `child_payload_set`/`_unset`, `return_in_inner_walk`/`inner_walk_return_two`, `in_walk_other_subtree`/`in_walk_two_below`, `tree_left_value`/`tree_two_down`. Overwritten: `negative/own_list_loop_walk_keeps.c` (the `twin:`, `Pins:` and `Pre-registered` lines only; `git diff` shows no other change and its `expect:` line stands). `tree_search_two_down` is in (80 s).
Header comments only, before the copy: `nested_twice` and `_two` say their program was corrected; the "is a guess" notes say the first run confirmed them.

## Open
- The eight slow files: to re-time on your build with the smaller depth; over 120 s then, smaller or a pair in `tests/long/`.
- C and KEEPS sets: not moved.
- The moved tests have not run on `$W/build`. Their outcomes are from il-analyst-l-b's first build (report 3), which lacks whatever has changed since, the depth change included.

## Counsel calls: none. Processes: none left.
