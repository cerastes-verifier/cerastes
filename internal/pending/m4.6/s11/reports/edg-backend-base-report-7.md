# edg-backend-base report 7 (M4.6 session 11): c3d against the base: ZERO differences

Run from $S/base-wt with only the binaries replaced ($S/frozen/c3d, SHA256SUMS OK after the run), setup as report 3
($S/c3d/bin). [R] every item.

| check | result |
|---|---|
| rejections.py --base (-j 3, 215 s) | rc 0, 4867 runs, 7021 lines, identical to the base record; no MISMATCH with any header |
| raw outputs (rejtexts.py -j 3, 172 s) | 4867 runs, every one exit 2; 0 differ after reading base-wt as $W (30 differ as written, paths only; line 1, the command, is not compared) |
| regeneration of the tests with `defined` (7 s) | 37 tests (2 of them doc examples), 70 .vpr and 70 .map written, 0 missing, all byte-identical to the base's |

The 37 are the tests regen_vpr.py selects (6624) whose text, or the text of a header under tests/ or doc/ they include
(transitively, line splices removed), holds the word `defined` anywhere: a superset of "in a condition"
(edg-backend-base/definedtests.py; list in c3d/defined-tests.txt). The other 6587 tests were NOT regenerated with c3d.
Self-test, driver self-test, lints, Silicon: not part of this job (not run). Fixtures equalled base-wt's before and
after. No process of mine is running. base-wt is kept until you remove it.
