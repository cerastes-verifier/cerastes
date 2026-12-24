Emitted Viper of record 0076 item 23, Parts B1 and B2 (a predicate loop over a list held by reference), for `RefLoopTests` (test_lint_viper.py) and `RefClassTests` (test_lint_mutate.py).

- `ref_local_*.vpr`, `ref_place_*.vpr`: the VIR self-test's cases of `src/viper/selftest_cases95.inc` and `selftest_cases96.inc`, as `cerastes-vir-selftest` writes them (B1: a local's cell; B2: the pointee `*n`).
- `pred_addr_loop_{build,filter,nested}.vpr`, `pred_place_loop_{fill,move,two_places}.vpr`: drafts of the C tests of the same names, emitted by the B1 and B2 builds (`verify --std=c23 --keep-vpr`); the file paths in the maps are cut to `tests/` and `third_party/`.

Regenerate from the same sources when the lowering's text changes; never edit a row to make a test pass.
