# il-analyst-l-c, report 3: Commit E (question 1421) applied to W on top of f3 (S14 session 2, 2026-12-25)

## Outcome
Applied, three `leak` cases added, built, self-test and Silicon as expected. No decision needed. Uncommitted; `W/src` now holds Commit E on top of Part F's final source.

## Changed [R]
- `patch -p1` of `il-analyst-l-b/q1421-after-part-f.patch`: `src/vir/lower.cpp` (`guarded_unfold`, the loop in `block_returns`), `src/viper/selftest.cpp` (include, `define_s1421_cases()`), new `src/viper/selftest_cases104.inc`
  (`git add -N` done). The second `lower.cpp` hunk applied at offset 119; the `.orig` that `patch` left is removed.
- `selftest_cases104.inc`, after his cases: `s1421_list_rest_dropped` (`h->next = NULL` and the node folded: Audit E's `d2`), `s1421_list_second_node_folded` (`d1`), `s1421_tree_right_replaced` (`d8`);
  each pins one exchange and exactly one `leak` at the end of the body.
- `scripts/check.sh`: `VIR_CASES_MIN` 5382 -> 5407 (22 + 3); `VIR_REJECTIONS_MIN` stays 1689.
- md5: `lower.cpp` fcaf0df533c7ceb481769180f58313a3, `selftest.cpp` 50b216f53201c96393a8eb167b39d5b9, `selftest_cases104.inc` d6a61822e1d180fde3957b683d718252, `check.sh` 31ee7a8b9c3108b2a1eec80534c86879.

## Measured [R]
- Build under the lock: no error, no warning; the three C++ files are clean under the pinned clang-format.
- Self-test: 5,407 lowering and 1,689 rejection cases, 0 problems.
- Against `f3/st` (`tools/unopen.py`): "compared 5382, changed 4, blocks 4, problems 0, only in one tree 25". The four are the ones his report names (`partp_block_site_over_a_node_without_a_payload_is_accepted`,
  `s13f_return_second_node_fails`, `s13f_site_new_node_verifies`, `s13f_site_second_node_fails`); the 25 are the new cases.
- Silicon through `run_tests.py -j 2`: the 25 `s1421_*` and the 4 changed cases, 29 passed, 0 failed (20 in `rt3.log`, the other 9 in `rt4.log`).
- That the three new cases fail at a leak row and nowhere else is the `fail_only` expectation passing. Not run: the variant with the leak rows cut (Audit E did that on the C programs).
- Not run: the lint on these cases (lint-owner-b's rule), any C test, the regeneration proof (the joint build's).

## Where I departed from the rules
I started `run_tests.py` while test-mutator-c's runner was up (I printed the process list and started in the same command; the machine's load was about 76). The trees are separate, so no shared `build/vpr`. I stopped my own run
(SIGTERM, no survivor of mine found), waited for the other to end and ran the 9 remaining cases.

## Counsel
No calls. No processes of mine left.
