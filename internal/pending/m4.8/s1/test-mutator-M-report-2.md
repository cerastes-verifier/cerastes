# test-mutator-M, instance 2: Commit 3 (the mutation tool)

## Verdict
The four items are built, each with self-tests; both patches are renewed and applied to HEAD give the tree's four files byte for byte.
Nothing is committed or staged. `git apply --cached --check lane-m/commit3-tool.patch` passes. The clang4 lane and its frozen tool were not touched.

## Built (scripts/viper_mutate.py, scripts/test_viper_mutate.py; all in commit3-tool.patch)
1. B1: `amount-raised` is in `STRENGTHENING` (docstring, the class loop of the cover test).
2. A bound class's group key has a 4th part, the changed comparison (from `desc`, folded like the row). The two variants of one `<=` stay one
   group. Old result files load unchanged. The comparison is shown as a last column.
3. `--owed`: the main section holds the covering classes only; "Rows made stronger" has `### Unexplained` and `### Explained` (with the kill
   that explains). Explaining classes, `DROPS_OR_WEAKENS`: assert-, exhale-, clause-, conjunct-, measure- and walk-linkrow-dropped, and
   bound-widened. Freeze, walk and chain mutants that move or repeat a statement explain nothing.
4. New `--not-measured FILE` (repeatable, needs `--owed`; the lane's `not_measured.txt` format; a malformed line is exit 2). Invalid results
   and listed entries count alike. Section "Not measured (unexplained)": every GROUP with no mutant that has a verdict (wider than "row": a
   timed-out `assert-dropped` beside a killed `guard-true` is still listed). A strengthening group there is explained by item 3's rule. An
   entry whose row cannot be read is listed by test and Viper line. A listed bound mutant has no comparison, so a measured one of the same row
   does not cover it.

## For the reading
- Command: `viper_mutate.py --vpr-dir S/base/vpr --from-results all.jsonl --not-measured not_measured.txt --owed survivors.md`.
- `--owed` still does NOT show tests that ran no mutant at all (`base` results: the base differs or timed out, likely in tests/long; and
  `failed_tests.txt`). The reading takes `base_differs.txt` and `failed_tests.txt` in by hand, or say and I (a next instance) add a section.
- Over every 8th error test of the base regeneration with SYNTHETIC verdicts (no Silicon): 22,549 results, all 6,276 bound descriptions
  carry their comparison, the report takes 16 s. Expect a few minutes and a large file for the whole corpus.
- Record 0067's amendment (the orchestrator's file) does not mention the comparison key or `--not-measured`; add if wanted.

## Ran
- Commit 3 state (HEAD archive + commit3-tool.patch, scratch under lane-m/): test_viper_mutate 130 OK, test_mutate 393 OK (9 skipped, no build).
- Tree state: test_viper_mutate 132 OK, test_mutate 394 OK.
- 14 hand mutations of the new logic against the newness tests: all fail a test.
- NOT run: the 12 SiliconTests (Silicon; your "no Silicon runs", and my changes are to grouping and the report), the other suites,
  `--check-headers` (no test or harness file changed by me).

counsel calls: none. Processes of mine left: none (the clang4 lane container is instance 1's and runs on).
