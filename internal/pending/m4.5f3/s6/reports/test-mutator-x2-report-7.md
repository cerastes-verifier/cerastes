# test-mutator-x2 report 7: the 28 new files on frozen/x5: 28 of 28 pass, no correction

2026-12-15, run 15:28:04 to 15:28:31 UTC (27 s at -j 5, one runner). [R] throughout; log `build/m4.5f3/s6/test-mutator-x2/x5run/run1.log`.

## Outcome
- **Build check:** `sha256sum build/cerastes` (054f5b65...) and `build/cerastes-fe` (089eb589...) equal `frozen/x5/SHA256` [R].
- **Header fix first (the rejections.py abort):** the 18 files of `edg-backend-x3/badhdr.txt` were the 5 positives (`annotations/seq_class_count_types.cpp`, `seq_class_integer_types.cpp`, `seq_class_lemma_inductive.cpp`, `seq_class_lemma_locals.cpp`, `seq_class_shapes.cpp`), which I had written with a `// twin:` line pointing at a negative (a positive must not carry `twin:`: tests/README.md, "the positive test a must-fail test was derived from"), and the 13 negatives whose twin is one of those positives (so their twin was not a plain positive). I deleted the `// twin:` line of the five positives; **no `expect:` line changed** (a positive's expectation is only `verified`; the twins' expect lines and the file lines of every negative are untouched, since only the positives lost a header line). My generator now omits `twin:` for a positive. `python3 scripts/run_tests.py --check-headers`: `9374 of 9374 headers ok, 0 orphan golden files, 1 skipped` [R]. I did not run `scripts/rejections.py` itself (not asked, and a run of the tool is the edg-backend's).
- **New pin (28th new file):** `tests/annotations/negative/seq_class_reject_lemma_local_no_initializer.cpp`: a lemma local `cerastes::seq<int> u;` with no initializer, `rejected cerastes-ghost @ L13`. Probed first on x5 (no Silicon): `cerastes-ghost` "the local u without an initializer (a lemma's local is declared with its value) (record 0074 item 16)", the same text the C spelling `cerastes_seq(int) u;` gives [R]. Native ok in both compilers; markers equal the expect line; twin `tests/annotations/seq_class_lemma_locals.cpp`.
- **The run:** `python3 scripts/run_tests.py -j 5 -v` on the 28 files (the 26 of report 6, the `sizeof` member-pointer pin of its addendum, and the lemma-local pin): `86 passed, 0 failed, 0 skipped, native-ok runs: clang 28, GCC 28`, exit 0 (28 verify or front-end results, 56 native runs, 2 canaries); every one of the 28 has its PASS line (checked by name) [R].

## What the x5 run settled (the x4 disagreements of report 6)
All five that disagreed on x4 now pass: the lemma positives and their two twins (`seq_class_lemma_inductive`, `seq_class_lemma_locals` verified; `..._wrong_ensures` postcondition @ L20 and `..._wrong_check` check @ L35, each one error), the no-initializer ghost pin (`cerastes-ghost` @ L12), the lemma address pin (the two `cerastes-sequence` rejections registered as x4 printed them, L11 and L14, still the x5 output: the "UNSURE" in its header did not materialize), and the `sizeof` member/function/data-member-pointer pin (three `cerastes-sequence` rejections) [R].

## Corrections (question 160)
None. No expectation line of any new file was changed, before or after the run.

## Findings
None: no must-verify failed, no twin verified, no twin's error at another line or category, no pin refused with another tag. The twin graph and headers are clean.

## State
No process of mine is running (`ps` for run_tests.py, viper_mutate.py, lint_viper.py empty). Nothing outside `tests/` edited by this task; no commit. Files: the 28 listed in `build/m4.5f3/s6/test-mutator-x2/sf/run28.txt`.
