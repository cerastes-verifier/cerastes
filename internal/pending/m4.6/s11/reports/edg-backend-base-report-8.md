# edg-backend-base report 8 (M4.6 session 11): c3e against the base: ZERO differences

Run from $S/base-wt with only the binaries replaced ($S/frozen/c3e, SHA256SUMS OK after the run), setup as report 3
($S/c3e/bin). [R] every item.

| check | result |
|---|---|
| rejections.py --base (-j 3, 205 s) | rc 0, 4867 runs, 7021 lines, identical to the base record; no MISMATCH with any header |
| raw outputs (rejtexts.py -j 3, 130 s) | 4867 runs, every one exit 2; 0 differ after reading base-wt as $W (30 differ as written, paths only; line 1, the command, is not compared) |
| regeneration of the tests with a byte from 0x80 on an #if/#elif/#define line | **the set is empty, so nothing was regenerated with c3e** |

The empty set: of the 6624 tests regen_vpr.py selects, none has such a line, in its own text or in a tests/ or doc/
header it includes, nor a non-ASCII -D in verify-options (edg-backend-base/nonasciitests.py). A plain grep over
tests/ and doc/ finds one file with such a line, tests/scalar/negative/config_read_hidden_paste_utf8_digsep.c, a
`rejected` test (covered by the rejection runs above).
Extra, not asked, for clause (j): no selected test has a string literal on an #if/#elif line (or a universal
character name on a directive line) either (stringcondtests.py). The one non-negative file with a string on such a
line, doc/modules/ROOT/examples/verifying/has_include_pasted_rejected.c (a `rejected` doc example, outside
rejections.py's directories), gives the same output with c3e as with the base (c23, exit 2; c++20 not run).
So the must-verify side of c3e has no regeneration evidence of its own beyond c3d's (37 tests) and c3c's (all 12709).
Self-test, driver self-test, lints, Silicon: not part of this job (not run). Fixtures equalled base-wt's after the
run. No process of mine is running. base-wt is kept until you remove it.
