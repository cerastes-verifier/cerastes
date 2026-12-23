# test-mutator-a2, report 8 (S16 s1, lane A): runs on `frozen/a2`

**Outcome: everything on the prereg. The 14 new files pass in both modes (28 of 28); native-ok 28 of 28 on their 6
positives; the two `cover_read_*_wrong.c` VERIFY on `frozen/base` in both modes (4 of 4: the older hole); the other 26
tests emit byte-identical Viper on a2 and a1 (52 of 52 files), so they were not rerun.** [R]

- Runner `test-mutator-a2/run_a2.py` (evaluation `run_tests.evaluate_verify`, lane A's `build/env.sh` pointing at a2; one
  `flock lane-a.slot` per Silicon run). `once-a2.tsv` (5 to 16 s a run, load 5 to 15), `base-wrong.tsv`, logs `runs-a2/`.
- Text comparison: each of the 26 tests in both modes emitted by a2 through the no-Silicon hook (`vpr-a2text/`), compared
  byte for byte with the file my a1 run kept (`vpr/`): 52 identical, 0 differ. This agrees with il-analyst-a3. So report
  5's results and timings carry over to a2 for those 26.
- Lane A's 40 new tests are therefore all shown on a2: 26 by identical text to a1's passing runs, 14 by run.
- V-A: not rerun, as instructed (byte-identical to a1's per il-analyst-a3; not checked by me).

Not run: a1 on the 14 (the prereg's a1 column stays a prediction except where marked measured); base on anything but the
two wrong tests; lint; the mutation lane (after Commit 1).
