# part_l: the emitted Viper of the lemma cases (M4.5f3 session 4, Part L)

Round l2 (2026-12-14): every file here is the encoder's own output, NO hand edit.  The 25 `lemma_*` `.vpr` / `.vpr.map` pairs are the VIR self-test's
lemma cases as `src/vir` lowers them in build `l2` (`build/m4.5f3/s4/l2/selftest/`, byte-identical: `cmp` each); the lowering now writes the marker the lint reads
a lemma's method by, the comment line `// C/C++ lemma `<name>`` right above its `method` (`lint_viper.py`, `lemma_methods`; record 0074 item 16 (g): a lemma's method keeps
the prefix `f_`, so nothing else in the text tells it from an ordinary function's).  The four `ctest_*` pairs are the C tests' own Viper (mode c23) of
`build/m4.5f3/s4/l2/vpr/tests/memory/` (final regeneration, run id 20261214T154700Z-5cea4c08), copied unedited.
Line numbers the tests use: `lemma_seq_len` 45 the marker, 46 the head, 47 and 48 the `requires`, 49 the `ensures`, 50 the `decreases`,
53 the copy of the formal, 62 the `sq_in` row, 64 the call, 69 and 70 the head and `requires` of the `__wf` method.

`ctest_unfold_steps` and `ctest_locals_three_types` are the Viper of the C tests `tests/memory/lemma_unfold_steps.c` and `tests/memory/lemma_locals_three_types.c`.
They hold the shapes the self-test cases do not: ghost amounts (`amt_0: Perm`) in a lemma's head and its `__wf` method's head, the amount actual of a call (`perm(...) / 2`, a temporary), a pointer argument that is the temporary `t__0 := v_a__0`.
Lines: `ctest_unfold_steps` 46 marker, 47 head, 175 `t__0 := v_a__0`, 189 the call, 279 the `__wf` head; `ctest_locals_three_types` 74 marker, 75 head, 157 the call, 173 the `__wf` head.

`ctest_loop_sum_dispose` (`tests/memory/lemma_loop_sum_dispose.c`) and `ctest_nodes_count_values` (`tests/memory/lemma_nodes_count_values.c`) hold the two shapes of round l2's widenings (`LemmaWideningTests`):
the guard copy `sq_in(sq_drop(G, 1), lo, hi) ? pf_seq_sum(sq_drop(G, 1)) : 0` in `nodes_unroll`'s `ensures` (line 100; the `__wf` method's eight rows of `p_n__0 == p_n__0`: lines 327 to 331, 333, 335, 339), and the framing rows `assert PRIOR ==> (perm(P(a)) > none)`
over a guarded unit of a `check` (`ctest_nodes_count_values` lines 174 and 176; 173 the held row, 177 the `check`).

`ctest_cellarg_param` and `ctest_cellarg_malloc` (the orchestrator's `build/m4.5f3/s4/probes/cellarg/c1` and `c4`: `CERASTES_GHOST(lem(*p))` over a pointer parameter and over a malloc'd pointer; copied unedited) hold the pointer's own cell as a lemma call's argument, `v_p__0.v_int`, with its three rows above the call.
Lines: `ctest_cellarg_param` 54 to 56 the rows `assert v_p__0 != null`, `perm(v_p__0.v_int) > none`, `v_p__0.d_int`, 58 the call; `ctest_cellarg_malloc` 59 to 61 the rows, 62 the call.
