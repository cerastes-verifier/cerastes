# edg-backend report c1: Part D's proof, items 1 to 3 (2026-12-27, UTC)

S = build/m4.5e1f/s1. Tree S/d2-wt, frozen S/frozen/d2. Base: S/a2/vpr, S/a2/rejections.txt, S/c1/st.

| step | result | time | log |
|---|---|---|---|
| 1 regeneration of d2 (-j 4) | 17342 written, 0 missing | 953 s, 02:54:16 | d2-logs/regen.log |
| 1 unorderd.py d2/vpr vs a2/vpr | 17328 in both: 17154 identical, 174 restored (with maps), 0 failed; only new 14 files (7 tests); only base 0 | 23 s | d2/unorderd.log, d2/v-d.txt |
| 1 V-D's receivers (edg-backend/vd-check.py) | 174 files, 87 tests; every moved row is over a structure, row or matrix; 0 over cells; 0 files without a moved row | - | d2/vd-check.log |
| 2 rejections d2 vs a2 | records identical; 6402 raw texts, 0 differ | 207 + 191 s | d2/cmprej.log |
| 3 Silicon set | 40 tests: 34 must-fail with an expected error on a call line, plus every tenth of the other 53 (6) | - | d2/v-d-negatives.{txt,log} |
| (4, early) self-test d2 | 5555 cases, 1717 rejections, 0 problems | 26 s | d2-logs/st.log |
| (4, early) unorderd d2/st vs c1/st | 161 restored; 9 new orderd_*; 6 differ only in header comments (bodies restored) | - | d2/unorderd-st.log, v-d-st.txt, vd-check-st.log |

The six: e1e2c1_call_local_array_too_long_fail, e1e2c1_owning_caller_too_long_fail, e1e2c1_owning_forward_one_more_fail,
e1e2e_rowrange_call_forward_past_fail, e1e2e_srange_call_local_array_too_long_fail, e1e2f_mprange_call_forward_past_fail:
Viper reason insufficient.permission instead of assertion.false (the marked row fails, not the shape row), and 3 expected
errors become 1 in three; the map's category (permission) and C line are unchanged (edg-backend/st-residual.py).
"Call line" (item 3): a map row of that C line whose message starts `calls ` or `passes `.

Not run: item 4 (waits for the lint-owner): lint over d2/vpr and d2/st, check.sh's floors, encoding.md, the assembled snapshot.
No prover run; nothing edited outside S/ in this task.

## Item 4 (Commit 2's assembled proof)
Snapshot of record for code: e2 = refs/tmp/e1f-s1-e2 (210a148a3c), S/e2-wt, S/frozen/e2.  Final: e4 =
refs/tmp/e1f-s1-e4 (c909b4b76d): against e2 only scripts/lint_viper.py, scripts/test_lint_viper.py and documents differ.

| step | result | log |
|---|---|---|
| floor, encoding.md | VIR_CASES_MIN 5555; one sentence (order D) | - |
| e2 vs d2-wt | src, tests, include equal; self-test 5555 = d2/st; V-D's 174 programs emitted identically | e2/steps.txt |
| corpus lint (d2/vpr), final lint | 17342 files clean, 893 s | e4-logs/corpus-lint.log |
| self-test lint, final lint | 5555 clean | e4-logs/st-lint.log |
| token corpus test, final lint | OK | e4-logs/token.log |
| format, --check-headers, static stages | green (14355/14355) | e2-logs/static.log |
| harness self-tests (vlibc pin) | 279 + 7 classes (2571 tests) green, no JVM; none imports lint_viper.py | e2-logs/selftests-*.log |
| trial merge, 40-line rule | as Commit 1: selftest.cpp main() and check.sh floor; the same six pairs; documents | e2-logs/trialmerge.log, near40.log |
| docs build, doc examples, --html (last, W's text) | clean, 0 problems, 04:20Z | e4-logs/build-docs.log, doc-examples*.log |
Not run: the lint's three suites (coordinator's); the 9 classes that start Silicon; no prover run.  e3's lints were stopped
or superseded (they ran a lint file that changed at 03:56:37).  W/build was rebuilt from Commit 2's src.
