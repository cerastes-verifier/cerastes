# edg-backend-base report 4 (M4.6 session 11): c2b against the base: ZERO differences, as pre-registered

Run from $S/base-wt with only the binaries replaced ($S/frozen/c2b), setup as report 3 ($S/c2b/bin from mkbin.sh).
[R] every item.

| check | result |
|---|---|
| rejections.py --base (-j 3, 199 s) | rc 0, 4867 runs, 7021 lines, "identical to" the base record; no MISMATCH with any header |
| raw outputs (rejtexts.py -j 3, 147 s) | 4867 runs, every one exit 2; 0 differ after reading base-wt as $W (30 differ as written, paths only; line 1, the command, is not compared) |

config_read_command_line_paste_gate_utf8.c reports the base's text again in both modes. Fixtures (include/,
tests/vlibc, scripts/testdata without __pycache__) equalled base-wt's before and after; c2b's SHA256SUMS OK after.
Regeneration: not run (c3 gets it). Self-test, lint, driver self-test, Silicon: not part of this job (not run).
No process of mine is running. Outputs: $S/c2b/{rejections.txt,rejections.log,rej-out/,rej-compare.txt,times.txt}.
