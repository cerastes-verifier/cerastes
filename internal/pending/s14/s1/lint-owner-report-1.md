# lint-owner, report 1 (S14 s1, Step 1: Commit Q's row in the lint, with Audit Q's item)

**Outcome: done. The lint requires the (C2, payloads) rows at every depth, 1 too; the regeneration with Commit Q lints clean.** The worktree holds only Commit Q's changes of my files. [R] = run or read this session.

## Files for Commit Q (the three `deep_payload_d1.*` are new and untracked)
- `scripts/lint_viper.py` (`read_fold_block` and three docstrings), `scripts/test_lint_viper.py` (`DeepFoldTests`)
- `scripts/lint_mutate.py`, `scripts/test_lint_mutate.py` (Audit Q's item)
- `scripts/testdata/predicates/deep_payload_d1.{c,vpr,vpr.map}` (new: the emitter's own output, depth 1, two payloads, call and return forms)
- `scripts/testdata/predicates/deep_payload_d2.{c,vpr,vpr.map}` (regenerated: the old text of its one-level `take` lacked the two new rows, so the new lint refused it; the `.vpr` differs by exactly those two lines, the map is the emitter's)

## What the rule accepts (positive identification) [R]
In every block of a fold on demand, root or nested: the last lines before its `fold` are exactly `assert (a != null) ==> ((a->m != null) ==> (block_of(a->m) != block_of(q)))`, one per payload member of the node and per block site, payload by payload. The sites are the `q` of the root's separation rows over the block's argument. A `!= block_of(` line anywhere else in a block is refused.
**Not decidable from the text (`viper_mutate.py`'s):** whether the clause list has a block site at all. A text that drops the root's separation rows together with the block's payload rows reads as a hand-over without a site; pinned as a listed admission (`test_the_block_sites_of_a_hand_over_of_one_level_are_not_demanded_of_the_text`).

## Audit Q's item [R]
`deep-separation-dropped` now also drops the payload rows of a fold on demand of one level (`one_level_payload_rows`). New test: 16 mutants on `deep_payload_d1` (4 hand-overs, 4 rows each), each refused by the real lint. `DeepClassTests` and `ChainClassTests` (every case that names the class or `DEEP_CLASSES`): 7 ran, OK.

## Proof [R]
- `$S/il-analyst-l/q-vpr` with the Q lint: `16086 files clean` (run 20261224T235338Z-255bdcc3). The one test added after that regeneration (`own_deep_root_payload_site_call.c`, c23 and c++20) also lints clean.
- **Deviation from the briefing's wording** "`base0/vpr` lints as before": it cannot for the files Q changes. Q changes 16 Viper files of `base0` (`lint-owner/changed.txt`); under the new lint those 16 give 190 problems (the missing rows and what follows from an unread block). The other files are byte-identical to `q-vpr`'s, which lint clean, so there is no new message outside the 16. `base0` was not linted whole.
- `test_lint_viper.py`: 2978 tests listed, 2978 ran, 0 failed (one process per class; `Check`, `Row`, `FnCheck` are no test classes). `test_viper_tokens.py`: 121 ran, OK (1 skipped). `test_lint_mutate.py`: 149 ran, OK, BEFORE Audit Q's edit; after it only the two classes above (the whole file takes 37 minutes here).
- The files were run directly, not through `run_selftests.py` (it rebuilds `build/`).

## Counsel calls
None.

## Part K (not in the worktree)
A first K1 lint, written against record draft 1 and the spikes, is saved in `build/s14/s1/lint-owner/`. It does **not** yet have the link row or the other changes of the revised record. `lint-owner-state.md` lists what is left and how to restore it.
