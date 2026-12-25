# il-analyst-L (third instance), report 2: the `check.cpp` rejection cases, Audit C's note 8, and the ghost `w_r` (Audit K, question 1417)

**Outcome: all done; no open decision.** `$S/il-analyst-l-c/k1-cases.patch` (Commit 1, against k1: `lower.cpp`, `selftest.cpp`, `selftest_cases101.inc`, `check.sh`) and `$S/il-analyst-l-c/partc-lower.patch` (Commit 2, against k1 + k1-cases).
Both apply in order to copies of k1's files and give the tested files byte for byte; the first dry-runs on $W [R]. $W/src was equal to k1 when the patches were written [R: diff -rq].
Both states are format-clean [R]. Commit 2 also needs edg-backend-b's `partc.patch`.

| State | lowering cases | rejection cases | self-test [R] | floors in check.sh |
|---|---|---|---|---|
| k1 + k1-cases | 5296 | 1656 | 0 problems | 5296 / 1656 |
| + partc-lower | 5301 | 1662 | 0 problems | 5301 / 1662 |

## Rejection cases
- Commit 1, 14 (`s14k_reject_*`): give-back missing, extra, moved, over an ordinary loop, over no loop, with an operand, at another position, first in a block, as an `if` arm, a statement twice; a jump's marks missing, in another order, on no jump; a `GiveBack` in a lemma.
- Commit 2, 6 (`s14c_reject_*`): head and step `unfold` on no kept walk, over another pointer, head not leading, head not inserted.
- The hook is one Kit member, `after_place`, called after `place_give_backs` in the rejection loop [R]. Sanity run with that call taken out: all 13 cases that use it then report no diagnostic, so each is refused for its own change [R].
- One conjunct no case reaches: `u->inserted` in `kept_unfolds` (check.cpp ~11246). `kept_walk` refuses a written `fold`/`unfold` first (the case `head_unfold_not_inserted` gets "the loop is no kept walk"). Fails closed either way.
- Note 8: the comment of `kept_resets` is back above it (in `partc-lower.patch`, which is where it was displaced).

## The ghost `w_r_<n>` [R]
- As specified: declared behind `w_c`, `:= false` with the other resets, `:= true` behind `w_h := v` before the entry `package`, a conjunct of the guard of `G`. No map row. Noted at the end of `$S/part-k-rows.md`.
- Self-test `s14k_walk_nested_did_not_run`: with k1's `lower.cpp` Silicon fails it (`invariant-preserved:wand.not.found`, the outer walk's wand); with the ghost it verifies. All 19 `s14k_*`/`s14c_*` files pass Silicon.
- `c4_limit_null_outer.c`: verified in c23 and c++20 (Commit 1 and Commit 2 builds); k1 gave exit 3.
- Planning programs (c23, Commit 1 build): as before: a1 to a7, c2, c3, c4, n1 verified; c1_dropfree `leak`, r4_append_early `leak`, n2_pairs and r1_spin `termination`. Alone: a1 4 s (4.0 before), a2 5 s (4.9); the batch ran at load 10 to 20, its times are not comparable.
- Regeneration, Commit 1 build against k1's (16088 `.vpr` each): 6 files of the three T-K programs changed; `il-analyst-l-c/unwr.py` takes the ghost out (6 declarations, 6 `:= false`, 6 `:= true`, 6 guards) and finds k1's files and maps: NOT explained: 0.
- The three programs, both modes: each one `leak` at its `expect:` line.
- Commit 2 build: the test-mutator's Part C drafts as they stand now (16 files) and c4, both modes: every exit and diagnostic line as expected (`il-analyst-l-c/run2/`). `native-ok` not run.

## Not run
`run_tests.py` over `tests/`, the lint, `viper_mutate.py`. The regeneration was not repeated for the Commit 2 state (its only lowering differences from report 1's build are the four ghost lines; report 1 showed Part C changes no existing file).

## Next
il-analyst-v-c's `open_nodes` change (question 1420) will move row indices in the self-test cases: I wait for his patch. Side tree `il-analyst-l-c-wt` stands in the Commit 2 state.
Counsel: none (0 of 3).
