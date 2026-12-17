# il-analyst-spike report 2 (M4.6 session 4, question 617): phase 2 measured

**Outcome row: No-go.** No candidate brings the two-local-array `strcmp` caller (`tests/long/vlibc/string_strcmp_equal.c`'s shape, full unit)
anywhere near 60 s clean. The best, K2o (the helper applied under `old(...)`), is about 20 % faster than the clean baseline (136 to 142 s against 165 to 167 s); the Silicon
options are within noise or worse. The limit stays listed (record 0075 item 14), home M8; this report is the evidence. Stopped early (50 minutes of the 3 h box, which started 12:51Z):
the reading is a clear No-go. The must-fail twin and the other shapes were not run (nothing to confirm). No process of mine is alive (`ps`: 0).

## Table [R] (`build/m4.6/s4/il-analyst-spike/times.log`; every row the full unit of `string_strcmp_equal`; Silicon as the driver starts it, 16 provers; load = 1-minute load before; UB = load >= 4, an upper bound)
| Run | Variant / option | Time | Load before | Verdict |
|---|---|---|---|---|
| base | real Viper | 229.0 s | 5.21 UB | verified |
| base2 | real Viper | 165.3 s | 2.60 | verified |
| base3 | real Viper | 166.8 s | 4.65 UB | verified |
| old | K2o | 142.3 s | 4.24 UB | verified |
| oldb | K2o (repeat) | 136.2 s | 5.97 UB | verified |
| qp0 | K1 `--exhaleModeQP=0` | 145.6 s | 5.66 UB | verified |
| qp2 | K1 `--exhaleModeQP=2` | 121.1 s | 5.53 UB | verified |
| qp2b | K1 `--exhaleModeQP=2` (repeat) | 178.0 s | 3.56 | verified |
| old+qp2 | K2o with `--exhaleModeQP=2` | 137.5 s | 3.75 (rose to 9.6) | verified |
| ghost | K2g (ghost `eq_g` argument) | > 300 s | 3.79 | timed out |
| sc2 | `--stateConsolidationMode=2` | 234.6 s | 9.09 UB | verified |
| sc3 | `--stateConsolidationMode=3` | > 280 s | 5.95 UB | timed out |
| eager10 | `--proverConfigArgs=smt.qi.eager_threshold=10` | 271.5 s | 4.27 UB | verified |
| noapp | diagnostic floor: the helper conjunct dropped from the `ensures` (not a candidate) | 19.7 s | 3.57 | verified |
(A run `qp2b` killed at the pause, rc=137, is not a result.) The recorded clean time of this test is 215 s (session 3); on this machine, binary and Silicon the baseline is 165 s clean.

## Reading [R for the numbers, I for the reasons]
1. **The whole excess is the helper's application plus its proof**: the same unit with the helper conjunct removed from `strcmp`'s `ensures` is 19.7 s [R]. Anything that leaves that application and its use (the caller must show `bytes_equal(a, b, 0, 3)` for two literals) leaves 130 s or more.
2. **K2o (application in the pre-call state)** takes only 20 % off (136 to 142 s against 165 to 167 s), so heap fragmentation by the call's exhale and inhale is not the main cost [I]; K2g, which computes it in the caller before the call and in the callee's `requires` (two applications), is worse (> 300 s).
3. **K1**: `--exhaleModeQP=0` 146 s (UB), `=2` 121 s then 178 s: no repeatable gain; K1 on top of K2o no gain (137 s). `--stateConsolidationMode=2` and `=3` and `smt.qi.eager_threshold=10` are not better (235 s, > 280 s, 271 s; mostly loaded, none clearly under the baseline).
4. A paired baseline was run at each load I could get (clean 2.60 once); the load stayed 4 to 6 for most runs because other agents' suites were running, so single times carry about 20 to 30 % noise (qp2: 121 s then 178 s). No row is within a factor of 2 of 60 s, so none depends on load.
5. Why the shape is slow [I, from session 3's statistics, not re-measured]: the quantified-permission value definitions (`qp.psmValDef*`, 79 % of 6.8 M instances) over cells that the caller wrote one by one (`t.v_schar := 97`, four singleton writes per array) and over which the helper's four quantified rows and the helper's two `ensures` (one with a negated quantifier) are applied; the function with recursion in its body adds an unfolding chain. Two string parameters have no cell writes and no `str_fz`: 8 to 13 s (session 3).

## What each candidate would cost if it had won (owner questions, not built)
- **K2o/K2g (encoding):** the application moves into the pre-state (`old`) or becomes a ghost argument: record 0075 item 14's text, the lint's rules for `old` in a contract (`old` is an allowed token), the Viper and map of every program that declares `strcmp`/`memcmp` (the two C++ array tests too), and V2's proofs of vlibc's `strcmp`/`memcmp` bodies against the entry-heap form (a risk never measured). Moot: no-go.
- **K1 (option):** `--exhaleModeQP` changes every program's Silicon run (a corpus timing and a check of verdicts the greedy mode might lose); the annotation `@exhaleModeQP` is not a lint token. Moot: no gain.
- Rejected on paper in report 1: `str_fz` as a method, the `Seq` helper, dropping the duplicate caller asserts (an `expect:` change), `--unsafeWildcardOptimization` (unsound).

## What might still help (not tried, home M8) [I]
Reduce what the caller proves: an initialization that is one quantified fact instead of four cell writes; a non-recursive helper (a quantifier form for `strcmp`'s equality that avoids the recursive function); or testing at a size where `strcmp` is called through a string-parameter function (the tutorial's advice, already given). These change the memory model or the helper's design (records 0032, 0075 items 7 and 14): a performance milestone, not a spike.

## Not done
The must-fail twin (nothing to compare); `string_strcmp_string`, `strcmp_and_strlen`, `range`, `differ` (no winner to check "no slower"); a stripped-caller run; `memcmp`; C++ forms. Files: `build/m4.6/s4/il-analyst-spike/{vpr,v,tools,times.log}`, this report, `il-analyst-spike-state.md`.
