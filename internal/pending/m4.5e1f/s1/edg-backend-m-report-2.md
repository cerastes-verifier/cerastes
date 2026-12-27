# edg-backend (3rd) report 2, M4.5e1f session 1: Commit 3's assembled proof (2026-12-27, UTC)

S = build/m4.5e1f/s1. f1 = refs/tmp/e1f-s1-f1 (789b5f4a4e; src = S/cp-wt/src, S/frozen/f1), f2 = refs/tmp/e1f-s1-f2
(e712cf36cb; W's final text, S/frozen/f2). V-C is empty: no old program changes.

| step | result | log |
|---|---|---|
| f1 build, self-test | 5570 / 1717, 0 problems, identical to S/frozen/p2's files; lint 5570 clean | f1-logs/build, st, st-lint |
| f1 regeneration against d2 | 17378 written; 17342 identical (unleast and tools/uncopy.py: 0 restored, 0 failed), V-C empty; only new 36 (18 tests): 28 with statements, unleast and uncopy refuse none | f1-logs/regen, unleast, uncopy, vc-new |
| f1 self-test files against d2/st | 5555 identical, 15 new least_copy_* | f1-logs/unleast-st, uncopy-st |
| f1 rejections against d2 | records byte-identical (8954 lines); 6402 raw texts, 0 differ | f1-logs/rejections, cmprej |
| f1 corpus lint, token corpus test | 17378 clean; OK | f1-logs/corpus-lint, token |
| check.sh floor | VIR_CASES_MIN=5573 (1717 rejections); encoding.md's sentence on copies matches f1's code | - |
| f2 build, self-test | 5573 / 1717, 0 problems; against f1 only least_copy_*: 4 new (.vpr), 1 gone (owned_output_first_slot), 0 changed; lint 4 clean | f2-logs/build, st, st-cmp, st-lint |
| f2 emission | 20 copy tests (40 programs; 36 with statements, 90 copy groups, 0 refused; lint 40 clean); 190 old programs with copy_arr_ or inhale identical to f1's | f2-logs/regen, cmp, copy-lint, vc-new |
| f2 format, headers, static stages, docs | 169 files conform; 14375/14375; green; build_docs and doc examples 0 problems | f2-logs/static |

Notes. The first f2 st-cmp line in f2/steps.txt is rc=1 and the first st-lint rc=2: my script counted the renamed case
as a fault and passed .map files to the lint; fixed and rerun (rc=0). W's encoding.md sentence on copies (with the
destination left out) matches f2's many_field_atoms, which leaves it out in narrower cases than the words (copy_object: fail closed).
Not run: the lint's three suites (the coordinator's), harness self-tests, classes that start Silicon, the 40-line trial
merge (as ordered), no prover run.
