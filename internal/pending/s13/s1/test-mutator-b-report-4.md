# test-mutator-b report 4 (S13 session 1): v2 (ee2b3cd5e3)

**Outcome.** Everything run on v2 passed; no header changed. The lemma pair of question 1212 is drafted; it is not in v2 and still owes its harness run.

- Harness on v2, 10 at once (`oldpc-v2.log`): the 16 files (changed or added after v1, the plain-pointer pin, the vlibc pin, both flips, both `strict_owner_direct` programs): 59 passed, 0 failed. The three `own_via_reject_*` (they emit no Viper, so nothing to compare; `oldpc-v2-rej.log`): 6 passed. The vlibc pin therefore carries the corrected sentence's lines and categories on v2.
- The other 38 V tests that emit Viper: `.vpr` identical between `v1/vpr` and `v2/vpr` in both modes; not rerun (`cmprun.py`).
- Part F: all 147 files of `part-f-run.txt` have identical `.vpr` in `f2/vpr` and `v2/vpr`. **No Part F program's depth counts a chain prefix**, so none was run. I also found no `x->a->b` chain in their source text.
- `run_tests.py --check-headers` on `v2-wt`: 13160 of 13160 ok, 0 orphan goldens. `scripts/test_run_tests.py` is unchanged from base to v2 and no pinned count moved; its `RealTreeTests` and `RealDocTreeTests` (8 tests) pass on `v2-wt`. The whole self-test was not run.

## Question 1212, in `test-mutator/V` and `gen_V.py` [R: `test-mutator-b/lemma-base.log`, frozen base, one run at a time through memrun]
| file (tests/memory/) | header | base, C23 and C++20 |
|---|---|---|
| `own_via_lemma_holder.c` | verified | verified, 9 s |
| `negative/own_via_lemma_holder_check_wrong.c` (twin: the value fact dropped from `requires`) | check L22 | one `check`, L22 |

Both compile with gcc and clang in both modes. **Owed:** run the two through the harness on the next snapshot (v2 refuses the positive; the fix is being built).
