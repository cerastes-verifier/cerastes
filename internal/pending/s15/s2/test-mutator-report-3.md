# test-mutator, report 3: table T-F for G1 stands; the corrections are in the files

**Outcome.** [R] `/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s15/build/s15/s2/t-f-g1.md`: the two approved flips and two survey pins (`fnptr_cell_reject_const_{global,static_local}.c`) are
`verified` on g1a in both modes; the other five survey pins keep tag, line and text. All nine programs compile clean as C23 and C++20.
No pin's `expect:` line was touched. **For the owner:** the two survey pins that now verify.

**Files** (20 positives, 54 negatives `const_stat_*`; `--check-headers` 14444 of 14444):
- No-atom callee no longer uses `p`; `(void)dec` replaced by a call; `reject_{check,contract,header_address}` `unsupported_expression`;
  `reject_lemma` `unsupported_annotation`; `header.c` already ran in both modes.
- New: `const_stat_scalar_pure_unapplied.c` + `_wrong` (no `&K` in code: accepted), `reject_pure_{applied,unapplied}`, `loop_local_pointer` (the limit).

**Where I did not follow a message literally** (each [R]):
1. `reject_{main_contract,bodyless}` keep `unsupported_annotation`: edg-backend's run gives that tag (`&K` is a `pure` argument there), and
   `reject_quantifier` likewise (its own text).
2. The unapplied `pure` function with `&K` in code is **refused** (the walk at the end of the run), so it is a negative; the positive takes no `&K` in code.
3. `reject_old` is `cerastes_old(*&K)`: refused by `old`'s own place rule (`unsupported_annotation`), so it does not reach the `&K` refusal.
4. `reject_predicate` is now an unapplied predicate with `&K` in code: an applied one is refused by the predicate reader's shape rules first (probes in `test-mutator/probe/`).
5. The `pure` and predicate files use `const int K` (external): with `static`, C warns #1031-D.

**Run beyond T-F** (frozen g1a, rejected runs only): `reject_{old,predicate,pure,pure_applied,pure_unapplied,header_address,check,contract,lemma}`,
both modes: each now as its header says. The other new tests: not run by me (step C).
counsel calls: none.
