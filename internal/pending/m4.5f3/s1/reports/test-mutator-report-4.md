# test-mutator report 4: S60 fixtures filed (2026-12-10)

Outcome: the 17 finished fixtures are in `tests/viper-smoke/memory/s60_*.vpr`, **byte-identical** to
`build/m4.5f3/s1/s60/fixtures/` (checked with `cmp`, none differs); no header changed (none needed) and no Viper body changed.
The `.out` files were not copied. 6 expect `verified` (s60_a_prelude_fns, s60_a_prelude_total, s60_a_reverse_loop,
s60_a_reverse_loop_len, s60_a_wf, s60_e_old_label), 11 expect one `error <kind>:<reason> @ L<line>` each (the twins).
Checks [R]: `python3 scripts/run_tests.py --check-headers` accepts all 17 (8663 of 8674 ok: the 11 not ok are the unchanged
`cerastes-sequence` pins awaiting A2's `diagnostics.def` line); every expected line (the 11 fail fixtures) points at an `ensures`,
`assert` or `invariant` line (checked by reading each line); none holds `inhale` or `assume`. The kinds used
(`assert`, `postcondition`, `invariant-preserved`, `invariant-entry`, each with `assertion.false`) are the vocabulary of the existing
smoke files (1250 `assert:assertion.false`, 22 `invariant-preserved`, 12 `invariant-entry:assertion.false`, 19 `postcondition`).
Not checked: that Silicon gives exactly these kinds and lines (the il-analyst ran them; the harness has not). Twins: the 11 fail
fixtures are the twins (each header names its positive); viper-smoke has no twin-header rule.
**Request: the runner.** I will run `python3 scripts/run_tests.py tests/viper-smoke/memory/s60_*.vpr` once, `-j 5` or less, when you say so.
State file updated; context use is moderate (no replacement needed yet).
