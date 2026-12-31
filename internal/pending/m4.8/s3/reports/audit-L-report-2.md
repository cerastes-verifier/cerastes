# Audit L, second read: the final rule (2026-12-31, Opus)

Files read: scripts/lint_viper.py, scripts/test_lint_viper.py in W, uncommitted, +232 -2; only what changed since report.md. No proof run by Silicon.

## Verdict: COMMIT
The two open comparisons are closed, the third spelling lets no contract ordering through, and each of the seven planted faults now turns a test red. Everything left over fails closed or is a text the lowering does not write.

## The questions
1. Does the third spelling (a local array) let through what my scratch copy refused?
   - A contract ordering: no. fuzz2.py, 9,000 random guards made of the three known tests with parts changed: no row that passes holds one of the orderings I planted, or an offset in a product or a `?:`.
   - A wrong read: only where the array's end is not a number (`offset_of(A) < n`). My copy took that for a membership test and then checked the read; the final rule does not know it, so it looks at nothing. The lowering writes a number there (a variable length array is refused).
   - The same holds in both versions for a wrong start (`0 < ..`, `1 <= ..`, `0 >= ..`): the row passes, whatever the `?:` reads (start.py). A range's wrong bounds are refused, a local array's are not. NOTE; no new round for it.
2. Count and `?:`: closed. `order-hidden-by-K-difference` and `S-offsets-through-ite` are refused now, in the 72 rows and in the 66. No other row of the 138 changed its answer. A count read from memory still passes, rightly.
3. The seven faults: all noticed. I planted 22, the seven and variants of them (rulemut2.py), 18 noticed. The four others: one is equivalent (only the right sides read); two concern the local array's bounds of question 1; one is a small gap (an offset in a product is not tested; the rule sees it).

## New, for s9.md (fails closed; not for this commit)
Two more spellings of a held range are refused though right. HEAD's lint refuses them too, S21's accepts them:
- a range at an offset: `cerastes_reads_range(a + 1, 2)` with `a[1] == 0 || cerastes_owns_block(q)` (p4/range_at_offset.c);
- a range under a guard of its own: `n == 0 || cerastes_reads_range(a, 2)` (p4/range_guarded.c).
s9.md line 785 names only the array of structures. A row of a matrix (p4/matrix_row.c), alone, is not read, like that one.
The new docstring of the test class says the same too narrowly ("The test of an array of structures is not known"): these two are not known either.

## Rerun on the final file
| What | Result |
|---|---|
| 72 rows, only the leak row changed | rule passes 37 (39 before); whole lint clean 1, the unchanged file |
| 66 files, the guard changed everywhere | rule passes 31 (33 before); whole lint clean 31 |
| gaps.py, last.py | all wrong texts refused, both right ones pass; my tightened copy and the final rule agree on the 59 files |
| plant.py | 104 planted, 0 survivors (report 2 says 124 again: it counts the 20 rows) |
| 30 marked files of the corpus | 0 findings |
| 13 kinds of line that are no token leak row | the old and the final rule answer alike |
| NegatedLeakRowTests, PointerOrderTests | 53 OK |
| p3/ptr_into_local.c, p2/range_and_local.c | clean now |

## Not tried
The full lint and the whole suites on the final file: I read the owner's log (21,289 files clean, started after the file's last change), I did not rerun them. The two `verified` verdicts are the owner's. lint_mutate.py. C++ sources.

I also started the owner's lint-owner/rulemut.py once. It writes temporary copies to S/lint-owner/rm, outside my folder, and removes them; I did not keep its output, so I claim nothing from it.
