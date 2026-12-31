edg-backend-8, report 1: both tasks done.

1. Comment: `src/viper/selftest_cases119.inc` (~line 690) moved under its brace; `scripts/format.sh --check`: 192 files conform; `$S/e8.comment.done` touched. I staged nothing; Part C is now committed as `74e82f06a9`.

2. `unname.py`: text alone tells the two kinds apart; no line-wise mode against the base was needed. The 10 (c) step now takes the `WF` form back only in an `assert` row of a method whose pointer P is taken first, after the row, by a method call with P as a whole argument or by `res... := P` (copies `t__<n> := P` and local `:= P`, before or after the row, stand for P). `X.field := P` is a store and keeps it. A row nothing takes is left, so the comparison fails (closed).
   Survey of all WF rows: base tree only stores; new tree (w3) stores, 22 calls, 10 returns, and the str_call_walking form (copy bound before the row, handled).
   `--test`: ok (new cases: return, result leaf through a copy, copy bound before the row, local copy, store kept, store row not taken back, store and pass in one method, function on a right side).
   Whole: `python3 $S/tools/unname.py $S/w3/vpr $S1/base/vpr` (30 s): 19889 programs in both; identical 15094, restored 4793, FAILED 2; only new 262, only base 4. The 2 are `tests/memory/negative/static_local_ext_block_borrowed_content.c` (c23, c++20), whose SOURCE `69e4885832` changed (question 2237), not the tool: with the base's source emitted by frozen/d1 (no Silicon; hook run) both modes compare as "restored" against the base. So 0 failed for every unchanged source; the tool's own run says 2. The five 10 (c) programs (10 files) and Commit 2's five programs are all in the restored list ($S/e8/restored.txt; output $S/e8/unname-w3.txt).

3. `internal/pending/s19/tools/`: unname.py updated, cmprefusals.py replaced by session 2's copy (it reads s2 and s1), order.py added, README has a section for the join.

Changed (unstaged, for your commit): internal/pending/s19/tools/{unname.py,README,cmprefusals.py,order.py (new, untracked)}. $S/tools/unname.py is identical to the kept copy.
Seen in passing: $S/w3/steps.txt records `regen rc=1`; I did not look into it.
No verifier runs, no clang4, no counsel calls.
