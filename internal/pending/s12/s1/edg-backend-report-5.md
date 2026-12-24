# edg-backend report 5 (S12 session 1): Commit 1's proofs on the merged tree, 19:10Z. No finding. Nothing staged but the .inc's intent-to-add.
1. W's EDG `76cfd06573`; `bootstrap.sh --build-only` rc 0, 0 warnings outside EDG; `S/frozen/new2/` (src diff sha in its README, unchanged at 19:09Z) [R].
2. T-U against `base2` [R]: Viper and maps 26019 identical, 113 proved (= `v2-list.txt`), 0 refused, 0 listed; self-test without `s12_*` 9706
   identical, 37 proved (= `v2-selftest.txt`). Regenerated from `base2-wt`; its 19 vlibc fixtures (compiled-in path) from W, `tests/vlibc` identical.
3. C3, `.vpr` and `.map` byte-identical to the text run on new1 [R]: **none has to run again.**
   - 113 V-1 programs against `il-analyst/regen1`; 38 `s12_*` against `st6` and `st5` (the 37 changed cases also equal `st1`).
   - S12's tests, 50 files, 100 texts: 84 against `new-tests/vpr`; 12 against `late/` (rerun with absolute paths, as `late/` was made: the only
     difference was the path spelling in the maps); 4 against `test-mutator/brk/v/*.new1.*` (report 5's two tests).
4. Rejections [R]: `--base base2` identical (5087 runs, 7252 lines); raw outputs 0 differ of 5087. Run from W, side `build/` on new2.
5. Self-test [R]: 4928 cases, 1418 rejection cases, 0 problems; `VIR_CASES_MIN` 4928 holds. `check.sh` itself not run.
`base2`'s corpus lint finished: 13122 files clean (`S/base2/DONE` updated).
Left, on your word: corpus, self-test and new tests' lint with Commit 1's lint; `--check-headers`, `format.sh --check`, `build_docs.sh`,
`check_doc_examples.py`; the bundle. A test added or edited after 19:02Z is not covered by 3. No process of mine is running.
Box lane: the pin 76cfd06573 is on GitHub now (in origin/cerastes, whose tip is 088182e8b1) [R: git ls-remote], so the clone there will find it; the recipe names it.
