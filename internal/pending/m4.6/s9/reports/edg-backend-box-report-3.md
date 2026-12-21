# edg-backend-box report 3: the full check at 47cc9a23 is green; box cleaned

Outcome: exit 0, last lines `check.sh: all green` and `check.sh: long tier: ran (CERASTES_LONG=1)` [R] (box build/m46s9-check.exit, log tail; copy: $S/box-full-check.log.gz, 179803 bytes, gzip of 35886 lines).
Times [R]: start 15:49:03Z; check.sh ended 18:56:37Z (log mtime 19:56:37 box clock, UTC+1); about 3 h 07 min.

From the log [R]:
- build: ninja current; EDG fork f6ef17b2 (clean), vlibc 3e4d20f8 (clean); Z3 4.16.0, JDK 17.0.20.1.
- lint: format.sh 139 files conform; check_paths 136254 paths ok; check-headers `10935 of 10935 headers ok, 0 orphan golden files, 1 skipped`; check_doc_examples `OK: 30 pages, 578 source blocks, 579 example includes, 524 examples, 0 problems`; mutate corpus lint `378 tests, 12919 mutants generated`; check_parts `10935 test files, 37 long: a partition for N in [1..9]`.
- edg configuration ok (386 options match cmd_line.c); check_vlibc_headers ok.
- harness self-tests (unittest suites): 1445 OK (1 skipped), 79 OK (1 expected failure), 2551 OK, 121 OK (1 skipped), 103 OK, 13 OK, 72 OK, 299 OK, 190 OK (5 skipped), 45 OK, 33 OK, 50 OK (the check_parts suite included); no failure.
- tests (one line, not split per tier): `30911 passed, 0 failed, 12 skipped, native-ok runs: clang 5962, GCC 5962`. The 12 skips: tests/differential/verifast (no expect headers) and 11 files "runs on macos only (decision 0031)". `grep -c '^FAIL'` = 0.
- Viper lint of the tests' .vpr: `12692 files clean` (run 20261221T163819Z-0f76c843).
- VIR self-test: `4802 lowering cases written, 1418 rejection cases checked, 0 problems`; run `4802 passed, 0 failed, 0 skipped`; its lint `4802 files clean`.
- token table: 1 test OK. Walker oracle: `136 goldens, 1924 facts checked, 0 failed`. Docs: antora built, `check_doc_examples --html: OK: 31 html files, 578 code blocks, 0 problems`. check_parts verify: the partition lines in the lint section and its unittest suite OK (no separate `verify` line in the log).

Cleanup on the box [R]:
- Before (19:04:34Z): zombies 0 (0 ours); `df -h ~` 874G, 365G used, 465G avail (44%). The container held only docker-init, sleep, and the ps.
- `docker rm -f m4.6-s9-check`: done (printed the name). Deleted ~/cerastes-e1e2/m4.6-s9.bundle, m4.6-s9b.bundle and the temporary m46s9-check.log.gz. In the lane: deleted refs/tmp/m4.6-s9 and refs/tmp/m4.6-s9b (`git for-each-ref refs/tmp` empty) and build/m46s9-* (boot, check, check1 logs and exits; the copy is local only: note run 1's log m46s9-check1.log, the 1693-byte doc-lint failure, is gone; its content is quoted in report 2).
- The lane stays detached at 47cc9a231f6e2fd6e290f4dcd1077a64702064e5, status clean.
- After: zombies 0; df 874G, 365G used, 465G avail (44%) (the earlier 485G used was before others' cleanup, not ours: our run writes under the lane's build/ only); no m4.6 container; no process of ours (grep of ps for m4.6/m46s9: 0); ~/cerastes-e1e2 holds only `base`.
Locally: deleted $S/m4.6-s9.bundle and $S/m4.6-s9b.bundle (no *.bundle left). No local process of ours.
