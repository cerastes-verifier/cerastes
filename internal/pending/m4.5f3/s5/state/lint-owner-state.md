# lint-owner state (session 5)
Started 01:40 UTC 2026-12-15. Status: surveying (task 1). Files changed: none yet.
Scratch: build/m4.5f3/s5/lint-owner/ (survey.py, survey1.txt).
Next: design rule in lint_lemma_call_rows (scripts/lint_viper.py near lemma_call_problems), then twins, mutants, proofs.
Processes started: none.
01:5x: rule built (lemma_row_problems, lemma_callee_rows, _substitute_actuals in scripts/lint_viper.py, hooked in lemma_call_problems); class LemmaCallRowTests (8 tests) in scripts/test_lint_viper.py before InstanceMeasureRowTests, passing. Part_l README test count unaffected.
Next: base/vpr survey when BASELINE-DONE exists; mutants (scratch mut/); record text; proofs.
02:0x: prefix-exactness dropped (false positive: CERASTES_CHECK before a lemma call; check_then_lemma fixture pins). Fixtures scripts/testdata/lemma_rows/ (2 files + README). LemmaCallRowTests: 10 tests pass.
Corpus: 136 lemma vpr files in base/vpr + part_l etc: 0 problems. Survey in build/m4.5f3/s5/lint-owner/survey_cls.py output.
Next: mutants (scratch mut/), record text, proofs (CLI lint with token check, lintcmp, full test_lint_viper, test_lintcmp, test_lint_mutate), report.
02:1x: mutants M01-M22 killed (mutate_rows.py in scratch). Proof pass started: CLI lint over base/vpr (background, out cli-base-vpr.out; process python3 scripts/lint_viper.py + its java) - stop if still running at hand-back.
02:1x (restart): code final (struct-pointer wf clause implied). Proof runs in background: cli-base-vpr.out (task birowtzfn), cli-selftest-testdata.out (task bfrz2mv6n). Both processes mine: stop at hand-back. Next after they end: lintcmp base-tree vs scripts (jobs 4) over base/vpr and base/selftest; full test_lint_viper.py; test_lintcmp.py; test_lint_mutate.py; report.
Also running (mine): lintcmp (task bttmct39f -> lintcmp.out), full test_lint_viper (task b5urs2arm -> test_lint_viper.out). Then test_lintcmp.py, test_lint_mutate.py. Then write report (draft facts: 187 lemma calls in corpus+part_l, 67 opaque callees, 5 with mixed clause row not compared; mutants M01-M22 incl M03b all killed).
02:3x: first full test_lint_viper run: 5 LemmaTests failures (existing clean cases that edit a call's argument without its rows): fixed by editing their ops (rows consistent), 48 tests of LemmaTests+LemmaCallRowTests pass. Rerun of full test_lint_viper in background (task bcn5e6p1t -> test_lint_viper2.out). Report draft: build/m4.5f3/s5/lint-owner-report-1.md (fill PROOFS_TABLE at the end). Proofs done: CLI base/vpr 10541 clean, selftest+testdata 4578 clean, lintcmp 14982 files 0 newly refused, test_lintcmp OK (13), test_lint_mutate OK (59).
02:35 all proofs green; report written; hand back
