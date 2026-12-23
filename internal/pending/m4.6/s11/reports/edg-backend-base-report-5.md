# edg-backend-base report 5 (M4.6 session 11): c2d against the base: ZERO differences, as pre-registered

Run from $S/base-wt with only the binaries replaced ($S/frozen/c2d), setup as report 3 ($S/c2d/bin). -j 2. [R]

| check | result |
|---|---|
| rejections.py --base (732 s, machine load 20 to 33) | rc 0, 4867 runs, 7021 lines, identical to the base record; no MISMATCH with any header |
| raw outputs (rejtexts.py, 371 s) | 4867 runs, every one exit 2; 0 differ after reading base-wt as $W (30 differ as written, paths only; line 1, the command, is not compared) |

Fixtures (include/, tests/vlibc, scripts/testdata without __pycache__) equalled base-wt's before and after; c2d's
SHA256SUMS OK after. Regeneration: not run (comes with c3b). No process of mine is running.
