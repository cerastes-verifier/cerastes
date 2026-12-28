# test-mutator-b report 5: part B's harness run and the unfold-only test

**46 landed files pass in both modes [R].** Sources as u2; `$W/build` brought up to date through the lock (rc 0). `S` = build/s18/s2.
- 45 files: `178 passed, 0 failed, 0 skipped, native-ok runs: clang 42, GCC 42` (`test-mutator-b/harness-u.log`, rc 0).
- `own_via_cond_unfold_only.c`: `10 passed, 0 failed, 0 skipped, native-ok runs: clang 2, GCC 2` (`harness-u46.log`, rc 0); w0 `permission` at the written `unfold` (L41), u2 verified, both reads' steps hold `v_have__1 != 0`; headers 15372/15372.
- Two changes against the auditor's probe: `switch ((int)(have && ...))` (clang `-Werror` refuses a boolean switch condition, so `native-ok` failed without it), and `// twin-exempt:` (no new negative: its condition's twins are the `own_via_cond_*` ones).
- `test_viper_mutate.py` `SiliconTests`: `Ran 12 tests ... OK`. The class hard-codes 4 and 2 jobs (no job option); run through `test-mutator-b/silicon_two.py`, which caps each `mutate_case` at 2 without editing the file.
- `run_contracts.py`: not run (no `main` in the new programs). Mutants: after the commit.
