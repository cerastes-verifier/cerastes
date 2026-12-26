# edg-backend-e, report 1 (S15 session 1): the proof of l4 stands

All [R]; detail and commands: `build/s15/s1/proof-l4.md`.
- No existing program is hit: 10,734 base self-test files byte-identical; of 16516 base `.vpr` 40 files of 24 programs changed, all explained by `unfreeze.py` (maps included), 0 not explained; rejections differ from the base only by the 6 flipped files, one dropped line and new tests; 2 texts differ (struct_local); no newly refused existing program; the 24 changed programs give the same 48 verdicts as at l3, all as `expect:` says.
- l3 to l4: no rejection line or text differs; Viper differs only in tests whose text changed and in `const_obj_local_loop_reads{,_keep}.c` (capped amounts, B1's guard gone). Both verify / fail as expected, both modes.
- `tools/unfreeze.py` learnt the capped amount and lost the guard rule; `unfreeze_test.py` 0 failures. The corpus has no capped amount outside new tests.
- Seen, not mine: the tree's lint accepts the capped amount (3 files clean). The lint over corpus and self-test files is lint-owner-b's; not run by me.
- Nothing edited in `W/src` or `internal/`; no commit. No decision needed. No counsel call. No process of mine left (`pgrep -c java` 0).

Next on your word: after Commit 1, the merge of `s14` (briefing 7), then Part C's patch.
