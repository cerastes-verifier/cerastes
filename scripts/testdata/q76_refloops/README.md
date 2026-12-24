Emitted Viper of record 0076 item 23, Part B1 (a predicate loop over a list held by a local's address), for `RefLoopTests` (test_lint_viper.py) and `RefClassTests` (test_lint_mutate.py).

- `ref_local_*.vpr`: the VIR self-test's cases of `src/viper/selftest_cases95.inc`, as `cerastes-vir-selftest` writes them.
- `pred_addr_loop_{build,filter,nested}.vpr`: the C tests of the same names, as emitted by the B1 build (`verify --std=c23 --keep-vpr`); the file paths in the maps are cut to `tests/` and `third_party/`.

Regenerate from the same sources when the lowering's text changes; never edit a row to make a test pass.
