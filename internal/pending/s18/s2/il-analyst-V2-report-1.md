# il-analyst-V2 report 1: the condition only beside a written fold (decision 6, question 1738); 2026-12-27
**Done. No STOP, no decision needed, no counsel call.** All [R] unless marked.
- `vir.h`/`vir.cpp`: `holds_written_fold(const Stmt*)` (written `Fold`/`Unfold` over an `Instance` of `is_list_predicate`, anywhere: `each_stmt`) and `Builder::settle_chain_conditions(f)` (else clears `when`, `when_extent`, `when_head_only` of every inserted `Unfold`). edg-backend's call is in: `encode.cpp:53996`.
- `check.cpp`: a `when` where the body holds no such step is an error (`written_fold_`, set before the body walk; in `chain_condition_rules`).
- No `unfolding` of a node predicate exists (a getter over one is refused), so the written statements are all there is to count.
- Self-test (`selftest_cases111.inc`): B2: `s18u_finish` now puts `FOLD(n); UNFOLD(n)` before the read in every `s18u_fn` case (`s18u_unset_link` had a written `unfold`): **no case lost its `when`**. New: 5 positives (written step in a nested block, a loop, a `switch` body; settle takes `C` off; `when_head_only` before a `Switch`), 10 rejections (no written step; only a user's predicate's; null statement; declared again in range; written in a controlling expression; `owning`, frozen, `ref_to_uninit`, zero-filled, compound-literal local).
- Run: 5887 lowering, 1887 rejections, 0 problems; all 11734 files of `base/st` byte-identical (40 new `s18u_*`); Silicon 20/20 `s18u_*`; lint 20 files clean; `format.sh --check` 179 conform.
- Mutants (private copies): 12 of 12 killed (the five flag arms, `Decl` arm, null-statement arm, checker rule, settle off/always, user predicate or inserted step counted).
- Driver, no Silicon (`il-analyst-V2/e2e/probe.c`): the function with a written step begins its chain guard with `v_have__2 != 0`; the one without has item 18's guard.
- **Not run:** corpus regeneration, the drafts (B1 is not mine), `run_tests.py` on `tests/`. No processes left.
