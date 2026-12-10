# test-mutator report 14: the run on frozen/a4 (2026-12-10)

Outcome: **716 passed, 0 failed, 0 skipped; no tool finding, no golden changed (no STOP); no test corrected.** All six
step-0 twins (report 13) passed on their first run with the expectations as pre-registered (tags and lines unchanged) [R].

- Binary [R]: `build/cerastes` sha256 9b41de3d0922c6ef... = `frozen/a4/cerastes`; `build/cerastes-fe` 8d159c844b6fbfb1... (checked before and after the run). No other runner of mine or the orchestrator's was active (ps); a `test_lint_viper.py SequenceTests` of the lint-owner was running (not a run_tests-family runner).
- Command [R]: `python3 scripts/run_tests.py -j 5 $(cat build/m4.5f3/s1/test-mutator/a4-files.txt)` (278 sources: the 139 sequence tests of tests/annotations (39 positives, 100 negatives incl. the 6 new), the 29 `build/m4.5f3/s1/a4/selftest/seq_a3_*.vpr`, the 110 golden sources of scratch/golden-sources.txt). Log: `test-mutator/a4-run.log`. Started 21:07:34 UTC, ended about 21:15 UTC (about 8 min wall; the log's own time line was lost to the backgrounded `time`). Native-ok runs: clang 151, GCC 151 (as on a2).
- Counts [R, grep of the log]: 716 PASS lines total; the 6 new files give 9 PASS lines (r01 c23 only; the other five in both modes except the two noexcept files, c++20 only), all PASS.
- No FAIL/ERROR line; every golden source passed (no golden diff). tests/ git status: only tests/README.md modified among tracked files (not mine, existing before this run).
- Processes: none left (checked ps).
Waiting for the orchestrator's second go for the mutation (-15) and the harness self-test (-16).

## Addendum (2026-12-10, after the orchestrator's item 0b, audit A4r)
Two more new twins, pre-registered from the audit's probes, run alone once on frozen/a4 (build/cerastes 9b41de3d0922c6ef): **3 passed, 0 failed** [R, `run_tests.py -j 2` of the two files]:
- `tests/annotations/negative/seq_wur_lookalike.c` (c23, c++20): `rejected cerastes-pure_function @ L11` (the function whose parameter is `int (*)(struct cerastes_seq_tag_ *) __attribute__((warn_unused_result))`; probe n10_wur_ptr.c). Twin seq_len_compare.c.
- `tests/annotations/negative/seq_wur_lookalike_cpp.c` (c++20 only; my addition): the same with `[[gnu::warn_unused_result]]` on the function type (probe n11_nodiscard_xx.c): `pure_function @ L11`.
Both passed with the pre-registered expectations; no correction. check-headers not rerun after them (the run's header check passed).
