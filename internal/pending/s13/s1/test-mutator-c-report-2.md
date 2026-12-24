# test-mutator-c report 2 (S13 session 1): Part V's lane, and the four twins through the harness (snapshot v3)

**Outcome.** Item 18 adds no check row of a new kind. No hand mutant of the inserted chain `unfold` or its guard makes a wrong program verify. The instance conjunct is needed (without it two must-fail tests end in exit 3); no test depends on the cell conjunct. The four twins pass the harness on v3 in both modes. `$W` untouched; no process of mine left.

## 1. Rows over Part V's must-fail tests [R: `v/shapes.py`, no Silicon; `$S/v3/vpr` against `$S/f2/vpr`]
- 34 tests (`own_via_*` and `own_list_strict_owner_direct_leak`); 3 are rejections with no Viper; 62 files (both modes).
- 36 check-row shapes are new (all `assert`/`requires`/`ensures` lines). The tool's way (rows at the expected lines): 158 (class, shape) groups, 44 new; 38 after folding member paths.
- The rest of the difference is not item 18's: the new programs' own path conditions in front of an `assert`, and which conjuncts a contract clause holds together. With paths folded, path conditions dropped and clauses split into conjuncts, ONE form is left that f2 has nowhere: `perm(x) >= (amt_0 + ((a == b) ? amt_1 : none))` with `a`, `b` two member addresses of different depth (`own_via_lemma_holder_check_wrong`, the two borrowed atoms' amount row). The same row kind stands on 7365 lines of f2's regeneration over shorter paths.
- So no row of a new kind: no Silicon run of rows.

## 2. Hand mutants [R: `v/hand.py`, `v/hand.log`; 44 runs, C23 and C++20 identical in every line]
(a) The `if (...) { unfold }` over a chain dropped from the positives:
| file | all chain sites dropped | one site alone |
|---|---|---|
| `own_via_read` | permission L22, L30 | each fails (L22; L30) |
| `own_via_tree` (3 sites) | permission L19 | V54 and V78 fail; V75 alone verifies |
| `own_via_free_leaf` (2 sites) | permission L19 | V55 fails; V85 alone verifies |

All three fail. V75 and V85 open the same argument as an earlier site of the method (V55, V56), so their guard finds the node open [I]: no-ops on those paths.

(b) One guard conjunct dropped at the chain site of the negatives:
| file (unmutated) | `perm(Q) >= write` dropped | `cell == none` dropped |
|---|---|---|
| `own_via_read_freed` (permission L21) | **exit 3**, internal L21 | unchanged |
| `own_via_read_null_link` (null-dereference L18) | unchanged | unchanged |
| `own_via_unset_link_beside_lists` (null-dereference, permission, uninitialized L25) | **exit 3** (permission replaced by internal) | unchanged |

Nothing comes to verify. The same picture as Audit B's for the variable's guard (record 0071 item 6): the instance test keeps errors in source terms (here the tests `own_via_read_freed` and `..._beside_lists` hold it), and no test depends on the cell test.

## 3. The four twins [R: `v/harness.sh v3`]
- `--check-headers` over v3's tree with them: 13166 of 13166, 0 orphan goldens.
- `run_tests.py -j 4` with the frozen v3 binaries: 8 passed, 0 failed (4 files, C23 and C++20).
- Names:
  - `tests/memory/negative/own_deep_second_cell_given.c`
  - `tests/memory/negative/own_deep_third_live_taken.c`
  - `tests/memory/negative/own_deep_payload_live_taken.c`
  - `tests/memory/negative/own_deep_payload_second_unset.c`
- Install directory for `sidecut.sh`: `$S/test-mutator-c/F/` (`tests/...`, empty `DELETE.txt`).
- **Not run:** on Commit 2's final snapshot (not named yet). `bash $S/test-mutator-c/v/harness.sh <name>` does it from `$S/<name>-wt` and `$S/frozen/<name>`.
