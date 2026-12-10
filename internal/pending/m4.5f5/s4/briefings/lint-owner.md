# lint-owner (a test-mutator instance), M4.5f5 session 4 (Part D)

Read `build/m4.5f5/s4/briefings/common.md` first. You own `scripts/lint_viper.py`, its tests
(`scripts/test_lint_viper.py`, `scripts/test_lint_mutate.py`, `scripts/test_viper_tokens.py`) and its testdata. Your
share of the 12 verifier runs: 1 (the lint's token check starts one JVM). Reports to
`build/m4.5f5/s4/lint-owner-report-<k>.md`; state file `build/m4.5f5/s4/lint-owner-state.md`.

The lint (record 0067: G rules, default deny) reads cerastes's emitted Viper. Record 0073 item 16 is its part in
this row. No rule changes in this session: only texts and test fragments, carried from session 3:

1. `scripts/lint_viper.py:5228`, `SEVERAL_LINKS = "a node with several links is not built before M4.5f5 Part A2
   (record 0073 item 2)"`, used at ~7903 (a getter's value over a predicate body with several nested instances). Part
   A2 is built; a getter over a node is M8 (record 0073 "Not built": "getters and `pure` functions" over a node, as
   record 0071 sends them for a list). Reword to the true reason and home; keep the rule as it is.
2. Any other lint MESSAGE (a string the lint prints, not a docstring) that names M4.5f5 or one of its Parts as future
   work: list them and reword each to its home or drop the stale clause. Docstrings that cite where a rule came from
   (e.g. "M4.5f5 Part C") are history and stay.
3. Re-read PL's notes 2 and 3 (`internal/pending/m4.5f5/s3/audits/auditor-report-10.md`): `test_lint_viper.py`
   ~27765 asserts a count with no fragment; the payload-to-link message (`lint_viper.py` ~5435-5438) is pinned only by
   a synthetic twin (~27773), since in the file-level twins the unit-side check fires first; the fragments at
   ~27610-27613 and ~27635 are the generic prefix "payload clause". Tighten each assertion to a fragment specific to
   the message it means to pin (line numbers may have moved: find them by content). No case's verdict changes.
4. Then run, once: `python3 scripts/test_lint_viper.py`, `scripts/test_lint_mutate.py`, `scripts/test_viper_tokens.py`
   (each must pass; report the counts against session 3's: `Ran 2059 tests` for `test_lint_viper.py`). Do not run the
   lint over a whole regeneration: the orchestrator schedules that run alone.

Report the diff (a patch file under `build/m4.5f5/s4/`) and the test counts.
