# lint-owner state (M4.6 session 1)

Role: lint-owner #1 (Step 0, read-only). Started 22:2x UTC, report written 2026-12-15 (see `date -u` below).

## Done
- Read briefing, common.md, plan sections 1, 2 (items 5-9, 11, 12, 14, 16-18), 3, 4, 5, 6; records 0067 (all), 0041 item 4 lint text (via lint_viper.py), spike-str.md S2a/S2a+/cross-cutting.
- Read lint_viper.py at: SQ block (16820-16940), lint_globals (2355-2640), lint_vpr (18060-18330), views (4380-4960), map ids (370-440, 627), prelude rules (15498-15600), wf formals (8405), token_check.py, allowed.txt, test_viper_tokens.py pins.
- Probes (read-only, no token check, scratch `build/m4.6/s1/lint-owner/`: h.py helper, p1..p8.py): see report §3.
- Report: `build/m4.6/s1/lint-owner-report-1.md`.

## Not done / next step
- Nothing edited in scripts/. Next lint-owner: start at report §5 (plan of rules), Part B (session 2): copy `seq_block` into a list-of-blocks `prelude_blocks`, `STR_FZ_LINES`, then `exists` confinement + `kw exists` + `application.precondition` admission, with batteries modelled on `SequenceTests` (test_lint_viper.py:27923-28150).
- Needs from others first: record 0075's final text; il-analyst's emitted shapes for (i) the string atom's rows (S61 a), (ii) `LIT_<k>` declaration form, (iii) read-only GB_ rows, (iv) `program_start` with params; the str_fz block text per element field (question Q1 in the report).

## Files changed
- none in the repo. Scratch only: `build/m4.6/s1/lint-owner/` (defs.txt, test-classes.txt, h.py, p1-p8.py, probe.py).

## Processes
- none running (python probes finished; no java started: the token jar/silicon were not available, probes used `lv.TOKEN_CHECK = False`).

## Notes
- CERASTES_JOBS: the lint's token check shards JVMs by `CERASTES_JOBS` or cpu count (token_check.py:376-388), up to 16 JVMs on a directory: run the lint commands with `CERASTES_JOBS=1` to stay inside a share of 1.
