# test-mutator-c, report 4: the B2 counts and lane, S2 + 834 on `s2f`, the S2 counts (M4.7 s7)

`S` = `/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.7/build/m4.7/s7`. [R] = run or read this session, [I] = inferred.

## Outcome
- **`S/counts-b2.patch`** (5218/1607 to 5240/1623) and **`S/counts-s2.patch`** (on top of it, to 5247/1634). Self-tests [R]: frozen `b2` states 5240/**1622** (the 1623rd is edg-backend-e's case, per his state file); `c834` 5218/1607 (834 changes no count); `s2f` 5225/1618, which with B2's 22/16 is 5247/1634.
- **B2 lane: run in full** (frozen `b2`, 3 jobs, `--vpr-dir` `test-mutator-c/lane-vpr`; 374 + 157 runs, about 45 minutes, nothing "not run", no invalid mutant, every unmutated file gave its header's errors) [R: `lane.jsonl`, `lane2.jsonl`].
- **Five twins added**, each passing in both modes on `b2` (10 runs) and killing its row. **B2 is now 54 test files** and the example.
- **S2 + 834 on frozen `s2f`, with the neighbours (397 files): 1259 passed, 0 failed** (native-ok clang 240, GCC 240) [R: `s2f-run.log`]. Headers ok (13204).
- **834 alone on frozen `c834` (no S2): 56 passed, 0 failed** [R: `c834-run.log`]. Headers ok (13154).

## Which set lands with which commit
| order | commit | set | counts |
|---|---|---|---|
| 1 | B2 | `S/test-mutator/B2/` (54 tests, the example, `DELETE.txt`: 1) | `counts-b2.patch` |
| 2 | 834/835 (`c834a`) | `S/test-mutator/Q834/` (20 tests: 5 verified, 15 negative; no `DELETE.txt`) | none |
| 3 | S2 (`cs2a`) | `S/test-mutator/S2/` (53 tests: 12 verified, 41 negative; `DELETE.txt` empty) | `counts-s2.patch` |

The pragma commits (832, 833) carry edg-backend-d's tests, not mine.

## Regrouping since reports 2 and 3
- `uncalled_output` and `difference` (with twins) moved from Q834 to S2: they are S2's behaviour.
- Left out of S2 (in `test-mutator-c/dropped-S2/`): `leaves_uncalled_output` (never landed, now accepted) and **`leaves_inline`**: under 835 the C `inline` function is refused at its definition, before the leaving rule, so the path it pinned (`definition_runs` false) is reached by no accepted-to-read program [I]. `Q834/`'s `inline_*` tests pin the refusal.

## Lane: the rows of item 23 for a place
| row | entry | back edge |
|---|---|---|
| held instance over the cell | `entry_unfolded` (new) | `pop_store_unowned` |
| counted (beside a plain holder) | `move_alias` | `move_back_alias` (new) |
| liveness | `entry_live_lent` (new) | `back_live_lent` (new) |
| separation | `fill_noinst`, `entry_live_lent`: by count only, it never fails alone (record item 23) | `pop_store_unowned`: the same |
| leak rows | - | `fill_dropped`, `move_keep_block`, `owning_framed_leak`, `pop_no_free`; the other leak kinds have no B2 twin (0070's rows) [I] |
| framing of the instance's argument | **no program changes verdict**: with it dropped, the written atom's row reports at the same line and category [R: `framing.py` on `pop_kept_cell`] | **no program**: the cell-back row (0038 item 7) and the framing row stand in that order, and cell-back fails first [R: map order; `back_shared` candidate] |
| written `owns(*n)`, the two write rows | each is covered by the other; **both dropped together is seen** on `entry_shared` (new): the error becomes `internal` [R: `double.py`] | **no program**: cell-back fails first |
| written `owns(*n)`, non-null, well-formed, in-bounds, value-wf | **no program** [I]: `n` is never assigned, so a held cell implies them | the same |
| written `owns(*n)`, "has a value" | **no program found** [I]: a callee that keeps the value defined passes it, and one that does not also loses the instance | the same |

Not item 23's, unkilled as before: the automatic amount rows of the parameter cell (0038 item 3) and the cell-back rows. `guard-true` and `bound-widened` kills say nothing about a dropped row.

The liveness twins need an `unfold`/`fold` around the call that lends the node's liveness: while the instance is folded the node is not known in bounds.

## Left
Nothing of mine is running. Worktrees to remove at cleanup: `S/b2t-wt`, `S/s2t2-wt`, `S/q834-wt`, `S/s2ft-wt`, `S/c834t-wt` (and test-mutator-b's). The S2 lane adds no Viper row [I]; if you want the VIR self-test cases per point of the rule named (my briefing's step 4), say so: **not done**.
