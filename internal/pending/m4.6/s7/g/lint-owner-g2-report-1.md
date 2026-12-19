# lint-owner-g2 report 1 (M4.6 session 7): full proofs of question 654's lint change

Outcome: ALL FOUR PROOFS PASS on the final code. No proof failed; nothing edited; no process left running. [R] throughout (logs in `$S/lint-owner-g2/`, S = W/build/m4.6/s7). Code checked: `git diff refs/tmp/m4.6-s7-g -- scripts/` empty before the runs and again after them. CERASTES_JOBS=1 for every lint.

1. Test suites, each whole (CERASTES_JOBS=1):
- `scripts/test_lint_viper.py`: Ran 2490 tests in 1401 s, OK (`tlv.log`). (Whole, on the final code: closes the earlier report's "not rerun whole".)
- `scripts/test_lint_mutate.py`: 88 tests, OK (`tlm.log`).
- `scripts/test_viper_tokens.py` with CERASTES_TOKEN_CORPUS=$S/base/vpr:$S/base/st: 121 tests, OK (`tvt.log`).
- `scripts/test_lintcmp.py`: 13 tests, OK (`tlc.log`).

2. Corpus lint at the tip's Viper:
- `lint_viper.py $S/base/st/*.vpr`: 4626 files clean, 0 refused (`corpus-st.log`).
- `lint_viper.py $S/base/vpr`: 12100 files clean, 0 refused (`corpus-vpr.log`, run 20261219T032833Z-32dc1430). (Whole, on the final code: closes the earlier report's "sampled on the final code".)

3. `lintcmp.py --base <git archive 506c145d scripts internal/decisions> --new W scripts/testdata`: 462 files, base 60 problem lines, new 60, newly refused files 0, new-not-in-base lines 0, gone 0 (`lintcmp.log`).

4. "Not looser", `lint_mutate.py --new W --base <archive of 506c145d> --classes <all 139 existing + tg classes list from lint-owner-g's allclasses.txt> --jobs 2 --max-per-class 6 --seed 2 --by-kind scripts/testdata` (6 per file and class, seed 2 so the sample differs from the earlier report's 2 per class at seed 1; `mut-trusted.log`, `mut-contracts.log`). Elapsed: trusted 33 min (13:11 to 13:44Z), contracts 50 min (13:45 to 14:34Z).
- scope trusted: 87 classes with mutants; 12320 mutants; clean under the new lint 2285; clean under the tip's lint 2439; REGRESSIONS (clean under new, refused by tip's) 0; clean(new) <= clean(base) in every class; the tool's final line "regressions 0, clean mutants of expected classes 0".
- scope contracts: 139 classes with rows; 18946 mutants; clean under new 5705; clean under the tip's 5816; REGRESSIONS 0; clean(new) <= clean(base) in every class; same final line.
- Sums computed from the per-class rows of the two logs (rows without a kind column). The 439 rows "not read" by the battery (pre-existing header line) are as before.
- Note: classes list was lint-owner-g's `allclasses.txt` (the 139 classes it used; I did not recount that the file has exactly the 139 existing classes plus 4 tg ones minus tg: the run reports 139 classes with rows in scope contracts, 87 in trusted, the same counts as the earlier report).

Concurrency: at most 3 single-threaded python processes of mine at a time plus one lint JVM; load average on the box 8 to 11 from other agents. Processes: all of mine finished (ps checked: no lint_mutate, lint_viper or chain scripts remain).
Not run / reduced: nothing in the briefing's list; the mutation run is 6 per class (not exhaustive), the argument beyond the sample is lint-owner-g's by-construction note [I].
