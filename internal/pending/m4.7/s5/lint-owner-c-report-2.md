# lint-owner-c report 2: the read row (step 2, Commit 6b), 2026-12-23T16:47Z

## Outcome
Done; Commit 6b can take the files below. On the final code (`lint_viper.py` sha256 9e8aea6d7b74): `test_lint_viper` in 6 shards 2,828 OK; `test_lint_mutate` 127 OK; `--check-headers` 12600 ok [R: `lint-owner-c/shards4/`].
Not run: Silicon, `run_tests.py` tests, `test_run_tests.py`, `test_viper_tokens`.

## The rule (`fn_read_rows`, applied in `masked_source`: an accepted line is `ensures true` to every other rule)
The row is the flag row of the same leaf with its consequent replaced by `(R.v_fn == R.v_fn)`, byte for byte otherwise, in the `ensures` of an `f_*__N`, `fnptr_call_*` or `fnptr_ext_*` method, after
`acc(R.v_fn, amt_j)`, `acc(R.d_fn, amt_j)` and the flag row; `amt_j` a `Perm` formal; R a chain over `loc(block_of(X), k)`, X a `Ref` formal; the value's `acc` also in a `requires`.
Guard and bounds: each ONE balanced parenthesized group (R3's F2). `||`, `&&`, `?:` only inside it.
`row.md`'s other form (the atom's `acc` rows where there is no flag row) is not accepted: it needs a marker, which a read atom never has.

## Corpus [R]
- His 36 files: regenerated with his build (`regen/new` no longer existed; `lint-owner-c/row/new`), one row each, clean.
- k1: the 60 new files, the 62 files that hold a read row, and the 5,121 self-test files: 5,243 clean (`lint-owner-c/shards3/L*.log`; run on a strictly stricter lint than the final one, see below).

## Tests and mutants
- Units `testdata/q76_elems/read_shapes` (his `shapes.vpr`, map paths made relative) and `read_type` (new probe: a contract type, so dispatcher and trusted method; `row/probe/read_type2.c`).
- 7 tests in `FnptrElementTests`, 1 in `ElemClassTests`; mutant class `fn-read-row` (both scopes), with R3's `?:` guard and a `<==>` guard on all four rows.
- Weakened readers fail the tests: any self-comparing `ensures` row (123 failures), no `requires` partner (1), no atom rows before the flag row (26), any row after the flag row (195) [R: `weakened2.log`, before the guard fix].
- R3's `d04`/`d05` are now refused, at the read row's line 377; `d06` (`(a) && (b) ==> (`, not one group) is refused too [R: `auditor-mutants.log`].

## The older gap (not closed, as your message says)
The older rules still take a `?:` guard on a flag or `acc` row (R3's d04 reports only line 377). One helper does not close both at no cost: requiring one group there fails 3 existing tests of `RangeAtomQuantifierTests`
(`v_p != null ==> forall` accepted clean), though the k1 corpus has only groups and bare names [R: `shards3/4.log`, `5.log`, `guards.py`]. Untried: refusing only a top-level `?` where the guard is split.

## For the orchestrator
- R3's F1 (a whole global array lent twice) is the emitter's: the lint refuses such a row today, so widening it needs this rule widened too.

## Files (for your `git add`)
`scripts/lint_viper.py`, `scripts/lint_mutate.py`, `scripts/test_lint_viper.py`, `scripts/test_lint_mutate.py`, `scripts/testdata/q76_elems/read_shapes.vpr{,.map}`, `read_type.vpr{,.map}`. Diff: `lint-owner-c/step2.diff` (final).
No process of mine is left.
