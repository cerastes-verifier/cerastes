# lint-owner report 1: Merge M's conflicts in the lint (2026-12-23T14:2x Z)

## Outcome

Merged; no conflict markers in `scripts/lint_viper.py`, `lint_mutate.py`, `test_lint_viper.py`. The base corpus is clean and
the suites are green. **No STOP:** S16's two rules refuse nothing that was tried. One finding outside the merge: a lint false
refusal that HEAD already has (below); it needs your decision. The three files are still `UU` in the index: the `git add` is yours.

## The merged functions

- `_held_lend_line` [R]: one function, `(code, live, cells, amts, carried, statics)`; `amts` stays the 4th positional (S16's tests
  call it so). Each side accepted the same static sums, so plain concatenation broke HEAD's test: S16's share reading takes
  the liveness sum first and HEAD's refusals (one local twice, another local's amount, outside `out_<n> :=`, not carried) are lost.
  Now: `_lend_share_sum` (S16) reads the shape; new `_held_static_shares_ok` (HEAD's conditions) vetoes it where a sum of two
  terms or more names a `static` local; `_held_static_sum` (HEAD) is left for the value and flag cells; new `_held_sum_terms`
  is the splitter both use. Module docstring updated.
- What that changes [R]: against `main`, tighter (the veto). Against HEAD, a `static` liveness term may now stand under its
  atom's guard and beside a parameter's share (S16's reading), and the sum must be followed by `) / (` (the lowering always
  divides: `lower.cpp` 23755).
- `lint_held_lends` [R]: computes both `amts` and `carried` per method. Right.
- `ro_body` (git, silent) [R]: S16's `ro_empty_split` and the row's `ro_mask_disjuncts` are independent. Right.
- `_lint_vpr_once` (git, silent) [R]: `lint_cover_guards` and `lint_routed_reads` run on `src` after the row's rewriting passes.
  Those rewrite body lines; both new rules read `ensures` only. Right.
- `lint_mutate.py` [R]: the row's classes, then S16's, then the old ones. `WINDOW_CLASSES` now ends at `s16-cond-wf-regrouped`;
  `S16_CLASSES` runs from there to `offset-dropped-hi`. All named sets are disjoint (265 classes, none twice; only the 15 base
  classes are in no set). `generate` (git) keeps both sides' branches.
- `test_lint_viper.py`: both sides' blocks appended, no top-level or method name twice. New: `StaticShareSumTests` (2 tests)
  for the veto; its mock shows that the veto is what refuses. No existing expectation edited.

## S16's two rules on this row's text

- [R] Viper of 159 cover, `fnptr_ext*`, `fnptr_static*`, `fnptr_ct_static*`, `owning_param_nobody*` tests and your `merge-tests*`
  through the hook, with the binary built 13:31:57Z (the merged lowering as of then): 287 files, all clean. In them: 66 covered
  methods without a body (6 `fnptr_*`), 56 routed `ensures` clauses (8 in `fnptr_*`), static leaves in 22. Runs with no Viper
  were front-end rejections (exit 2), in `negative/` tests.
- [R, by code only] A function-pointer cell (`.v_fn_...`) matches the routed-read regexes (`v_[\w$']+`); no emitted text has a
  routed read of one yet (Part R's results are the first that could).
- Question 795's form (`s->a` read beside a covered result) stays refused, as the owner keeps it; no test met it.

## Finding: the lint refuses a legal mixed routed read (HEAD has it too; lint only)

`$S/lint-owner/probe/m11.c`: a declared-only function whose result may be a leaf of an `owning` parameter or a leaf of a
handed-out non-owning `static` structure, with `ensures(r, *r == NULL)`. The lowering accepts it; the lint reports 2 problems
on `f_make__1` ("states something of a `static` local that is not the implicit atom ..."). [R] The same with HEAD's binary and
HEAD's lint (58d8bcb6), so the merge did not make it. Cause: `_static_leaf_read` (`lint_viper.py` 24971) wants EVERY leaf of the
chain to name a `static` local; here the chain is `st.c`, `st.d`, `s.a`, `s.b`. Whether Silicon verifies the program: not run.
The corpus has no such test.
**Proposal** (not built, it widens what the lint accepts): leaves of the chain may also be places of a parameter (`p_...`),
at least one still a `static` local's, the conditions still address tests; with a test on this file's Viper and a changed twin.

## Results

- Corpus [R]: `base0/vpr` (14,281) + `base0/st` (5,015) = 19,296 files, all clean, `xargs rc=0`, merged lint.
  (My first list was cut while the regeneration still ran, 12,380 of the 14,281; the count above is the full second pass.)
- Suites [R] (`lintsuites.sh`, `$S/lint-owner/suites/`): `test_lint_viper` 6 shards 2,804 tests OK; `test_lint_mutate` 123 OK;
  `test_viper_tokens` (with `base0/vpr`) 121 OK.
- Not run: Silicon, `run_tests.py`, the lint mutation sweeps, the harness self-test.

No process of mine is left. (`silicon.jar` processes seen at about 14:1xZ belong to another agent's runs; not touched.)
