# lint-owner-c report 2 (S11 s1): Commit 1's S3 fix (Audit LA-r2 B1); state of step 2, 2026-12-22 03:40Z

S = W/build/s11/s1. [R] = output I produced this session.

## Commit 1: done
- `S/c1/lint_viper.py` (sha256 d1eaa583...) and `S/c1/test_lint_viper.py` (8f0fe17d...) updated. Diff against cb9497fd with the four new
  fixture files: `S/lint-owner-c/c1fix2.diff`.
- `if arms_here:` restored before the `add`; S1 and the `while (` line's binding kept. The comment names the admitted shape and says the
  occurrence loop reads every body and header line with any `> none)` condition, `perm(X) > none` included.
- Tests: the no-cell-arm test now pins "not judged" (after the loop, and on a `while` line); a cell arm on a `while` line is refused (new);
  the cell-arm no-loop test stands; the auditor's two programs are accepted fixtures `scripts/testdata/s11/cell_chain_after_{site,call}
  .vpr{,.map}` (frozen/a1, no Silicon; byte-identical to the auditor's Viper), with a check that each really holds an unbound chain.
- Proofs on exactly this text [R]: `test_lint_viper.py` whole 2586 of 2586 (`suite_c1fix2.log`); `test_lint_mutate.py` 103 OK;
  `test_viper_tokens.py` 121 OK (1 skipped); `format.sh --check` 141 conform; rule-only over base, a1, b1 {vpr, st} 0 problems; 356 of
  356 arm mutants refused; 8 weakenings each fail a test, control passes (`weaken_c1fix2.log`).

## Step 2 (in the tree on top of the new c1 text; `scripts/testdata/s11b/`)
76 targeted tests of both steps OK on the combined text [R].

### Decision needed: four of Part B's new tests emit Viper the lint refuses (older lint limits; check.sh would be red)
Whole lint over the 165 changed or new b1 files [R] (`changed-lint.log`): 8 problems, all in 4 new tests, both modes; the other 157 clean.
- `heap_loop_null_root_array_member.c` and `negative/..._array_member_past_end.c`, line 55: a `forall` in the guarded contract
  `a == NULL || cerastes_owns_block(a)` of a structure with a `char` array member ("outside the shapes of decision 0059").
- `heap_loop_null_root_beside_part_param.c` and `negative/..._beside_part_param_wrong.c`, line 42: `int *x` in `x`'s rows read "under a
  structure type's table, and no type witness entry names `p_x__0`".
- `frozen/base` emits the same lines from the same files and the base lint refuses them [R] (`lintlimit/`): not Part B's text, not my
  change. `check.sh` lints everything the tests leave in build/vpr (line 155), so Part B cannot be committed as these tests stand.
- Options: (a) test-mutator reshapes the four new, not yet committed, tests so that they emit admitted text (what I would do; nobody has
  tried which shape that is); (b) two more lint admissions (new scope, each with its own tests and audit).

### Done
- Bounded mutant lint (`tl/bounded.tsv`): 65 files in scope (new tests, changed and new self-test cases), 63 mutants picked, at most 3 per
  (class, site, line kind): 6 refused (token-place invariant), 57 clean. Leak row: 453 of 453 refused earlier.
- Silicon, 40 runs, one at a time (9 inputs, 31 clean mutants; `silicon_cmp.log`): 19 mutants report their input's errors, 7 report more,
  **5 are not evidence**: the battery's `wrong-root` named a variable the method does not declare (`undeclared identifier p_a__0`), so
  Silicon stopped at the consistency check. No valid mutant lost an error.

### Left
1. Redo the 5 `wrong-root` runs with a declared third root.
2. Whole `test_lint_viper.py`, `test_lint_mutate.py`, `test_viper_tokens.py` on the combined text (about 12 min).
3. After the decision: lint the reshaped tests' Viper.
4. Report 3 with the diff against `S/c1/` (now: `diff S/c1/lint_viper.py scripts/lint_viper.py`, same for the tests).

No process of mine is running.

## Found, older than S11 (already given to the coordinator)
`w11.c` c11a's owner term without `offset_of == 0` (report 1).
