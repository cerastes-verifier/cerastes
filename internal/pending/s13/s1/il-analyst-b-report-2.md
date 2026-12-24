# il-analyst-b report 2 (S13 session 1): Audit F's B1 and S2 in W; the time of own_tree_two_children

## B1 and S2: fixed in `W/src`, proof holds [R]
- `lower.cpp`, `fold_node`: the payload separation row stands where `h.depth > 1`, the root too (was: nested only). At a return the root's row has the note (it goes through `h.separation`). d = 1 unchanged.
- `lower.cpp`, the call's stem: "... and folding one node back needs" / "... folding it back needs" (without "this function"). No map of `base/vpr` and no expectation held the words; no map changed by it.
- `selftest_cases100.inc`: three cases (root row at a call; at a return with the note; a one-level hand-over has none). `check.sh`: `VIR_CASES_MIN` 5225. `format.sh --check`: 159 files conform.
- Self-test: 5225 lowering, 1597 rejections, 0 problems. The six cases whose Viper has the row (three new, three older payload cases) PASS in Silicon (`il-analyst-b/fix/st-silicon.txt`).
- Regeneration against `f1/vpr` (`il-analyst-b/fix/vpr`, plus the 19 `string_src_*` vlibc programs in `fix/vpr-vlibc`, which only the worktree's own checkout can drive): 15632 files each side; EXACTLY the three programs the auditor named change (`own_deep_payload_beside_site` +5, `..._record_also_site_call` +3, `..._return` +2, in both modes), only separation asserts added, none removed, maps gain those rows alone (other entries renumbered).
- The auditor's probes, C23, one at a time (`fix/runs/summary`): b01, b02, b03, b05, b08 one `permission` error each, that row; b06, b07 verified.
- `part-v-vir.patch` REFRESHED (the floors conflicted): now on top of this tree, floors 5235 / 1605; `git apply --check` passes on W; the combined side tree builds, self-test 5235 / 1605, 0 problems. The old one is `part-v-vir.f1.patch`.

## The time of `tests/memory/own_tree_two_children.c` (C23) [R]
Pinned Silicon run directly on the old computer (idle, load below 4, the lane's lock held; 12 GB scope each; 16 provers; `--exhaleMode=2`), 3 rounds in rotation; medians. All runs verify. Files and raw output: `il-analyst-b/time/` (`variants.py`, `result*.txt`).

| variant | nested blocks | wall s | user s | of base |
|---|---|---|---|---|
| a base | 0 | 5.62 | 21.34 | 1.00 |
| b as emitted (d = 3) | 12 | 7.50 | 25.04 | 1.33 |
| c innermost level removed (d = 2) | 4 | 6.31 | 22.93 | 1.12 |
| d d = 3 without the flag conjunct | 12 | 7.55 | 25.21 | 1.34 |
| e nested blocks of the second link only | 4 | 6.32 | 22.92 | 1.12 |
| f level-1 bodies emptied, guards kept | 4 empty | 5.63 | 21.54 | 1.00 |
| h variant c with each body replaced by `assert false` | 4 | 5.69 | 21.40 | 1.01 |
| j b without the `assert`s inside the nested blocks | 12 | 5.78 | 22.15 | 1.03 |
| k b without the `fold`s inside the nested blocks | 12 | 7.48 | 24.80 | 1.33 |

**The 1.9 s is the number of asserts:** removing the 240 `assert`s inside the nested blocks gives the base time back (j), removing the folds changes nothing (k), and neither the flag conjunct, the branch or the guard's `perm` reads cost anything measurable (d, f); Silicon spends about 8 ms on each of those asserts although every nested block of this program is unreachable (the children are NULL: h's `assert false` verifies).
[I] A cap of 2 for trees would give 1.12 here; it would also lose the three-node forms of item 17, which I did not measure.

## Processes
None of mine is running, here or on the old computer (its run directory is removed). Nothing on the old computer's `s13` lane was changed.
