# edg-backend-e, report 2 (S15 session 1): the merge's proof stands

All [R]; detail: `build/s15/s1/proof-merge.md`.
- Resolved in `build/s15/s1/merge-wt`: `src/viper/selftest.cpp`, `scripts/lint_viper.py`, `scripts/test_lint_viper.py`, `scripts/check.sh` (floors 5497, 1717), `internal/encoding.md` (S14 deleted the old KEEPS section there: ours stays, not "both"). Commit 1 = l6 in code, so they apply to `W`'s merge in progress; `W`'s other code files equal `merge-wt`'s. Documents are yours.
- Self-test 5497 + 1717, each file one side's. Regeneration: S14's side by `unfreeze.py` (24 programs, 0 not explained), ours by `unopen.py` (69 programs, 170 blocks, 0 problems); no program changed by both. Rejections: none outside the sides. Lint over corpus and self-test clean; both lint suites whole, 3315 tests, 0 failed. No new T-L program.
- To note: a kept walk and a frozen local cannot be in one function (record 0070 item 11 refuses any cell local beside a predicate loop; older, fail closed). Briefing 7's walk programs as worded are refused; I gave Audit C file-level pairs and two of Commit E's instead, all as expected.
- `merged/` is kept as Part C's baseline. No counsel call, no commit, no process left. No decision needed.

Next on your word: Part C's patch.
