# edg-backend-base report 6 (M4.6 session 11): full differential of c3c against the base: ZERO differences

Tree at c220ed2e's tests ($S/base-wt), only the binaries replaced ($S/frozen/c3c, SHA256SUMS OK after the run),
setup as report 3 ($S/c3c/bin from edg-backend-base/mkbin.sh). [R] every item.

| check | result |
|---|---|
| regeneration (regen_vpr.py -j 3) | files expected 12709, written 12709, missing 0 (1034 s) |
| .vpr and .map against base | same list of 25418 files; diff -r: no difference; MANIFEST entries equal |
| rejections.py --base (-j 2, 264 s) | rc 0, 4867 runs, 7021 lines, identical to the base record; no MISMATCH with any header |
| raw outputs (rejtexts.py -j 2, 209 s) | 4867 runs, every one exit 2; 0 differ after reading base-wt as $W (30 differ as written, paths only; line 1, the command, is not compared) |
| VIR self-test (c3c's binary) | 4802 lowering cases, 1418 rejection cases, 0 problems; output files identical to the base's (diff -r) |
| driver self-test (cerastes --selftest) | 905 checks passed, rc 0 (7 s) |

Fixtures (include/, tests/vlibc, scripts/testdata without __pycache__) equalled base-wt's before and after. The
self-test counts and the driver's 905 are the pre-registered ones. Lints: not run. No Silicon run of the test
suite (not part of this job). No process of mine is running. Outputs: $S/c3c/. base-wt is kept.

Earlier: c3b's differential was stopped partway (superseded): 3095 of 12709 written with no difference, its VIR
self-test identical to the base; nothing else of it was run.
