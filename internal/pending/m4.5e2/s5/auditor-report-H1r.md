# AUDIT H1r (M4.5e2 session 5) — scoped re-read of the fix batch (saved by the orchestrator from the hand-back)

*(Note at the close: the probe directories this report names under `build/m4.5e2/s5/` (`audit-H1/`, `audit-H1r/`) and the snapshots `refs/tmp/e2-s5-*` were deleted at the session's cleanup; the probes that became tests are under `tests/memory/`.)*

**Verdict: no blocking finding.** No wrong program verified in 18 probes (build/m4.5e2/s5/audit-H1r/). Issue 1's
argument holds as read and as probed. Two should-fix items, five notes. About 31 of 30 minutes. Snapshot dedaff4f.

1. **Should fix (lint, fail closed):** the working-tree lint refuses the null-tested conjunct of a range place beside a
   structure's array part. The lowering's pairwise guard (lower.cpp:24455-24461) tests the other place's root
   `harrs[hj].hb` but compares against its `bound` (for a structure part a snapshot `t__N` of the member's first
   element): n5_struct_part_maybe_null.vpr:143 `... && tk_h2__0) && ((v_s__1 != null) ==> (block_of(v_q__2) !=
   block_of(t__5)))`; the lint's admission (lint_viper.py about :10614-10617) requires the null-tested name to be one
   of the two `block_of` arguments: 7 problems on n5 (a correct program that verifies; its false-check twin n5b fails
   with `check`); the other order n5c lints clean. No file in regen3 or build/vir-selftest has the shape. The changed
   branch `(h.whole || harrs[hj].whole)` with a non-whole partner has no test: n5, n5b, n5c are ready-made.
2. **Should fix (test):** `h1c_earlier_null_param` and its `_vacuity` twin (selftest_cases47.inc:615-625) do not
   exercise the fix: the emitted loop has no place for `r` and no null-tested conjunct (guard `(v_q__2 != null) &&
   tk_h2__0`, h1c_earlier_null_param.vpr:92); both would pass with the fix reverted. The `add_token` branch of the
   argument is pinned only at C level (heap_array_loop_owning_global_{contract_only,null}.c and twins, derived root
   `eb_1`). Rebuild the pair so the other root carries a token (a block site through a load), or re-describe it.
3. Note: issue 1's argument verified by reading (every token-carrying root's guards begin with `root != null`:
   lower.cpp :22436-22440, :22471, :22745, :22748, :22799, :22553, :22878; the range place's guard `tp.gt && held`
   :22852; confinement under `whole_place` / `h.whole || harrs[hj].whole`, `whole` set only at :22838 under
   `array_allocated(pt)`; owners unchanged :22697-22708). Residual of the same family (completeness only): `add_token`'s
   own conjunct (:22477) and the non-whole `: apart` branch (:22816) keep the form with no null test.
4. Note: issue 3: every existing caller of `literal_write_under` / `literal_element_write` unchanged; probes a4-a12
   (nested literals, `?:`, indexed array literal, structure literal with a call, `*&(int){n++}`) refused at the call's
   line, eight with the count's own text; `({ n++; })` refused as a statement expression.
5. Note: issue 4: the condition is exact for every view the encoder builds (encode.cpp:22221, :22146-22149;
   lower.cpp:9188); differs only for hand-built VIR (a text matter). Lint G2 covers both directions.
6. Note: the re-pointed texts change messages only; selftest_cases43.inc:233 is an expected rejection fragment edited
   in step with its message: mechanical, but an expectation: report it to the owner as such.
7. Note: the lint's null-tested admission is the lowering's shape for two range places and no wider; it does not
   check the premise (every place of O is off where O is null), which lives only in the lowering.
Not determined: byte-identity not re-run (confinement read); self-test count not re-run; C++ probe variants; a
non-compound `enk_temp_init` in C++ hiding an effect; the path nested literals take; a non-whole heap place declared
after a null root.
