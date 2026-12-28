# test-mutator-b report 3: the drafts under the narrowed rule (question 1738, decision 6)

**Drafts stand: 21 must-verify (flip included) and 24 must-fail; headers 15371/15371; positives compile with gcc-16 and clang-21, C23 and C++20 [R].** `S` = build/s18/s2.
Changed: a written step before the read in `negated`, `negated_null`, `twice_negated`, `case_negated`, `ghost_negated`, `root_null_link`, `root_null`, `limit_address_passed`/`_stored`, `address_mended` (4), `in_return`, `read_return_in_a_case`, `fold_mended::no_written_fold`; lines registered again (old copies: `test-mutator-b/drafts-before-1738`).
`root_null` and `no_written_fold` were not on your list: without a step they would test nothing.
New: `no_written_address` and `no_written_later_use` (from `h2`, `h5`, `f5` compare, `k2`), each with a `_wrong` twin (`check`) that the harness requires; `limit_compare` (`pointer-comparison`), `limit_call` (`permission`), both twins of `later_use_mended`.
In the call forms the written step is over a local node: a list parameter cannot stand beside the holder's block atom (`unsupported_annotation`).
Pre-check, both modes, every expect as registered [R: `drafts-u/outputs/pre1738-{w0,u1}`]: step-free files and `case_negated` on w0 (= u2's text for the former); files with a step on u1. Not pre-checked: `own_via_cond_case.c` (u1 refuses the labels).
Page probes `no_fold_call`, `no_fold_dispose_loop` got a local written step and verify on u1.
Owed on u2: all 45 in both modes; `python3 test-mutator-b/condcheck.py frozen/u2/cerastes` (item 4: with a step, u1's conditions; without, none; tried against u1, where it flags exactly the step-free functions); `root_null` Viper against w0 again; then B and C.
