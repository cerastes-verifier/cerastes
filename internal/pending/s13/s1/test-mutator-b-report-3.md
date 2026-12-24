# test-mutator-b report 3 (S13 session 1): Part V on v1 (f4946b9c57)

**Outcome.** Every V test gives its (corrected) header on v1. Three negatives failed in C++20 on a front-end warning and were changed. Audit U's two pins and re-read 1's vlibc pin are added. Both mends of question 1210 verify, so the record's sentence stands. **The files changed or added after v1 were run with `oldpc.sh --direct` only, not through the harness: the cut should run them with `run_tests.py`.**

## 1. The harness run [R: `oldpc-v1.log`]
`part-v-run.txt` without the removed cast pin and without the unset-link pin (49 files), 8 at once: 175 passed, 3 failed, 397 s.
- The 3: `own_via_cut_dropped.c`, `own_via_loop_peek_skip.c`, `own_via_switch_loop_skip.c`, C++20 only: `warning #550-D: variable "rest"/"next" was set but never used` (the front end does not count `(void)x` as a use; a test must be warning-free). The leak itself was right. The unused variable is gone from each program, the error lines move to L32, L27, L31. Rerun, both modes: one `leak` each, no warning.

## 2. Changed or new since v1 (question 160: new tests' corrections) [R: `v1-new.log`, `v1-warn.log`, `vlibc-*.log`]
| file (tests/memory/) | header | on v1 |
|---|---|---|
| `own_via_cast.c` (new; replaces the cast limit) | verified | verified, both modes |
| `negative/own_via_cast_null_link.c` (new, its twin) | null-dereference L18 | as header |
| `negative/own_via_unset_link_beside_lists.c` | null-dereference, permission, uninitialized L25 | as header, both modes |
| `negative/own_via_limit_unset_link_written_unfold.c` (new, U-2) | permission L34 | as header |
| `own_via_unset_link_mended.c` (new: both mends, one function each) | verified | **verified, both modes** |
| `own_via_loop_value_before.c` (new, U-3) | verified | verified, both modes |
| `negative/own_via_limit_loop_holder_chain.c` | twin now `own_via_loop_value_before.c` | permission L27 |
| `negative/own_via_{cut_dropped,loop_peek_skip,switch_loop_skip}.c` | leak L32, L27, L31 | as header |
| `negative/own_deep_vlibc_node_below.c` (new, C23, twin `own_deep_chain_in_main.c`) | permission L34, L46 | as header; on f2 too |

The vlibc pin's two errors are one per function (below the node handed over; that node itself). The auditor's L14 and L21 are L34 and L46 in the test's layout. f2 prints "... and folding it back needs `a->next` to be a block ..."; v1, older than that fix, still prints "needs this function `a->next`".

## For the cut
- Take all of `test-mutator/V/tests` (`gen_V.py` reproduces it) and **delete `tests/memory/negative/own_via_limit_cast_chain.c`** (v1 has it; it is in no `DELETE.txt` because main never had it).
- `test-mutator/F`: `own_deep_limit_plain_pointer_beside_list.c` is the only file differing from f2.
- `treecheck.sh F V`: 13160 of 13160 headers ok, 0 orphan goldens.

## 3. Texts of the V negatives, C23 [R: `v1-neg.log.d/`, 33 files, plus the vlibc pin]
Each gives its registered lines and categories. Two causes give more than one error, both registered: the unset link (three rows at one read) and `&n->next->value` (two lines).

Wrong:
1. `own_via_reject_link_to_block_site.c`: "use of a variable that is not declared here" for `node_free(n->next)`; every variable is declared. The text is the VIR checker's (`src/vir/check.cpp:9149` in f2) shown as `unsupported_expression`. Pinned as `rejected` by tag and line only.
2. `own_via_limit_unset_link_written_unfold.c`: "unfolds the list `o` owns, which this function does not hold": the function does hold it (the listed limit, U-2).
3. The limit pins' "the object it points to may have ended, or ... one past the end of its object": the objects are alive inside a list.

Odd: paths carry parentheses the source has not (`(n->next)->value`, `((s->head)->next)->next`, `((a->s)->head)->value`) beside `n->next` in the same output. The base prints the same (`test-mutator/V-logs/`).

## Times (old computer) [R]
- `own_list_strict_owner_direct.c`, the one positive of the list that was a positive before: alone, base 4.0 / 3.9 s, v1 3.9 / 3.9 s (C23 / C++20).
- V positives, 5 at a time (`v1-pos.log`): all under 120 s; over 20 s: `own_via_tree.c` 61, `own_via_free_leaf.c` 30, `own_via_loop_peek.c` 20.
- Negatives, 5 at a time: longest `own_via_tree_wrong_link.c` 36 s.
