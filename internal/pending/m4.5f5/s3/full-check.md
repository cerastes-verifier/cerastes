# M4.5f5 session 3: the full check (once, after Commit 5)

Where: the box (clang4.cpp.al), lane `~/cerastes-e1e2/base` at `ec9ae6dc`, container `m4.5f5-s3-check`
(image `cerastes-e1d:26.04`, `docker run --init`: Init=true), `CERASTES_JOBS=24`.
Command: `scripts/bootstrap.sh --build-only`, then `CERASTES_LONG=1 scripts/check.sh`.
Times (UTC): bootstrap 20:00 to 20:01; check 20:01 to 22:05 (exit file 0, read 22:06). New York: 3:00 PM to 5:05 PM.

Result: `check.sh: all green`, `check.sh: long tier: ran (CERASTES_LONG=1)`.
- tests: 23285 passed, 0 failed, 12 skipped (`tests/differential/verifast`, unported originals; and 11 macOS-only
  tests, decision 0031); native-ok runs: clang 4272, GCC 4272;
- harness self-test: 1315 tests OK (skipped=1), then 45 OK and 33 OK;
- viper lint: 9922 files clean;
- VIR self-test: 4331 passed, 0 failed, 0 skipped; lint 4331 files clean;
- token table OK; walker oracle: 136 goldens, 1924 facts, 0 failed;
- docs: antora built; check_doc_examples: 28 html files, 490 code blocks, 0 problems;
- EDG tree fork `f0ed5525` (gitlink, clean); vlibc `1636715f` (gitlink, clean).

Excerpt of the log: `full-check-excerpt.log` beside this file. The full log (1.8 MB), `s3-boot.log` and `s3-check.exit`
were deleted from the lane at the close; the lane's build at `ec9ae6dc` was kept.

Not reconciled: the lint's 9922 files here against 9914 in the local regeneration of Part P's proofs. The box wrote 28
Viper files from `tests/long/`; whether the local regeneration included that tier was not checked.
