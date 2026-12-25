# il-analyst-L (second instance), report 1: Part K with N in `src/vir/lower.cpp`

**Outcome: built and measured; the patch is `$S/il-analyst-l-b/lower-k.patch`.** It applies (`patch -p1`) on the worktree with Commit Q and il-analyst-v-b's four patches (iface, partc-vir,
place, selftest-kit). `$W/src` is untouched by me except the `format.sh` fix of Commit Q's lines (2026-12-25T00:53:14Z). Side tree with build: `$S/il-analyst-l-b-wt` (also has
`vir::place_give_backs(program)` in `encode.cpp` for testing: that line is edg-backend's). Frozen binaries: `$S/il-analyst-l-b/bin/`. Exact emitted text: `$S/part-k-rows.md`.

## What the patch holds [R]
- `lower.cpp`: `wrapper_decls` (item 2), the kept-walk block ("kept walks (record 0077)": ghosts, resets, entry `package`, invariant, the step with its rows, jumps, `G`, the K1 row, the wand and
  wrapper rows), `fold_node(..., step_links)` (item 5's order: block rows, link row, item 17's nested blocks, links'/siblings'/payloads' rows, the passed node's liveness row; no empty instance, no
  `fold`; one emitter for record 0073 item 8), `kept_rows_` (category and opening words of the step's and give-back's rows, the backstops included), `ret()` (innermost step in place, the rest with the
  rows, so in the landing), `Break`/`Continue`/`GiveBack` cases, `each_check` visits `more_checks`.
- `selftest_cases101.inc` (13 cases, new: `git add -N`), `selftest.cpp` (include, `define_s14k_cases`, the raw-rejection path calls `place_give_backs` too), `check.sh`'s case floor 5282 -> 5295.
- `selftest_cases55.inc`: the two old `listpc_walk_*` cases, count and index only: `2U, 0U` -> `33U, 32U` and `46U, 45U` (the K1 row is last); category `leak` and line unchanged.
  No `expect:` line of a test file changed.

## Proofs [R]
- Self-test: `5295 lowering cases, 1642 rejection cases, 0 problems`; the 15 cases of `s14k_*` and `listpc_walk_*` through Silicon: `15 passed, 0 failed`.
- Planning K and N programs, C23, unloaded (spike's time): a1 4.0 s (3.8), a2 4.9 (4.4), a3 15.6 (14.0), a4 4.6 (4.0), a5 4.4 (4.2), a6 4.1 (3.8), a7 3.7 (3.6), c2 5.4 (4.6), c3 5.3 (5.1),
  c4 8.9 (7.4), n1 5.5 (4.2): all `verified`. `c1_dropfree` one `leak` (K1 text), `r1_spin` `termination`, `r4_append_early` `leak`, `n2_pairs` `termination`: as `spikes.md`.
  `cmpspike.py`: 11 programs, 0 unexplained.
- Table T-P: `a1_last`, `a3_tree` verify; `own_walk_tree_left_value.c` (read `t->left->value`, go right) verifies; `own_walk_two_per_iteration.c` is one `leak` at the link row. PASS.
  **`own_walk_tree_left_value.c` takes 107 s unloaded** (116 s loaded): near the 120 s limit (tree rows are exponential in the depth: 378 step rows in a3): the test-mutator's call (long tier?).
- Cut proof (my Viper, `a1_last` with `w_p->next := null` after the advance): Silicon fails at the link row alone. (Without the row it still fails, at the root's held row, since the root has no
  empty-instance fold; the orchestrator's `x2.hole` had one.) A VIR self-test case cannot build the cut walk: `kept_walk` refuses a store of a node pointer and such a call, so it is lowered as today.
- Regeneration (side tree = Q + v-b's four + this patch, against `$S/base/vpr`): 16086 of 16086 written; changed exactly the three programs of table T-K (6 `.vpr`,
  their maps, MANIFEST and `.regen.lock`); `unwand.py` rc 0: `compared 16086 .vpr files; changed: 6 files of 3 programs; NOT explained: 0`.

## Found, for others
1. `unwand.py` (edg-backend's, updated meanwhile) accepts both step-row texts.
2. **Part C (item 10):** il-analyst-v-b's note asks the body's leading `at_head` unfolds to be lowered after `w_p := v` and before the condition. Not built by me (Commit 2).
3. **lint-owner:** every step row is `leak`, every give-back row `permission`; the wand/wrapper rows are one per walked predicate (not per walk); at a jump the step has the fold on demand
   over `v` and the instance's held and liveness rows (as the planning's Viper; the record names only the fold).

## Choices where the record does not say (revisit)
- At a jump: the instance's held and liveness rows stand with the fold on demand (item 5 names only the fold), with the back edge's text and category `permission`.
- Map notes: the step's rows carry "this is the loop invariant"; `G`'s rows carry none. Entry/step `package`, script lines, the wand invariant line: `internal`.
- A kept walk in a program with no heap (`heap_` false) is an internal error (fail closed): a list needs a block site.

## Counsel
None called (0 of 3).
