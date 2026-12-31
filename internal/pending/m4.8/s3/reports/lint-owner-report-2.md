# lint-owner report 2 (2026-12-31): Audit L's three items, the two tests

## Verdict
Items 1 (third spelling), 2 and 3 done; the fourth spelling is left. Both of the auditor's local-array programs verify. Final source: whole lint 21,289 files clean, both lint suites green.
Diff: scripts/lint_viper.py, scripts/test_lint_viper.py, +232 -2 against HEAD, uncommitted.

## Items
1. `_membership_cell` knows the local array's test (`block_of(A) == block_of(h) && 0 <= offset_of(A) && offset_of(A) < <number>`), alone and behind another; another cell, another default and no read are refused.
   Fourth (array of structures): NOT done, it is not the same few lines. It needs: `offset_of(B) <= offset_of(E) && offset_of(E) < offset_of(B) + K`, `E = parent_of(block_of(A))`, then (array member only)
   `0 <= offset_of(A) && offset_of(A) < n`, then `A == loc(member(loc(block_of(B), offset_of(E)), k), j)`, once more per member step; and `_negation_marked` does not see a row that holds only this test
   (no `== block_of(`), so alone it is not read at all. Beside a range it is refused (fails closed; p2/struct_and_range.c, range_and_struct.c). A line for s9.md.
2. Tests for the seven gaps and for item 1's shapes. lint-owner/rulemut.py plants 23 faults in the rule: all 23 noticed by NegatedLeakRowTests (the unfaulted control passes). It found one more gap, the range's upper end; tested too.
3. A range's count that is arithmetic over offsets is not a range test, and arithmetic over offsets is seen through a `?:`. A count read from memory still passes (the offset there is in an address).
Docstrings of the class and of the two functions say what the rule does, with what it does not read. Record 0088 (auditor's item 4) is yours; I did not read your change of it.

## Silicon (S/tools/memrun, frozen/side-join1, c23, java count 3 before)
audit-L/p3/ptr_into_local.c: verified. audit-L/p2/range_and_local.c: verified. Both are clean under the new rule.

## On the final source
- Whole lint: `21289 files clean`, rc=0 (lint-owner/fulllint2.log): side-join1/vpr and the 13 remaining new tests' 24 files (lint-owner/vpr13).
- lint_mutate, all classes over the 20 files against S21's lint: 0 regressions, only the control clean (mutate-20-final.log).
- Suites' lint classes (in lint-owner/sroot, current tokens jar): 366 classes, 4,140 tests, 0 failed. Correction to report 1: its 4,175 counted 42 rerun tests twice; that run was 4,133.
- Planted faults in the 20 real rows: 124, 0 survivors. NegatedLeakRow + PointerOrder: 53 OK.

## The two tests
Moved to internal/pending/m4.8/s3/tests-for-s9/ with the README, contents unchanged; you committed it (fc82c69bf7). `run_tests.py --check-headers`: 17,487 of 17,487 ok, rc=0.
Still naming them: the unheld file's `// twin:` line (old path, left as asked); internal/pending/m4.8/s3/mutate/p2-join.txt and owed-p2j.md name the negative test at its old path (not mine; records of a mutation run); Audit J's and two earlier reports. No page and nothing in tests/ or scripts/.

## Not run
check.sh, bootstrap, `lint_mutate` over files outside the 20 since report 1's rank run (the order rule it mutates did not change).
