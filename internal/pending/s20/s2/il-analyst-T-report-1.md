# il-analyst-T, S20 session 2: forms of the index rule (hand texts, direct Silicon), 2026-12-30 14:00-14:47Z

**Outcome [R]:** no form tried is shown to cost less than rule D's own rows beyond the noise. The cost that matters is in the BASE:
with `v[i] = z` it grows steeply with the number of leaves that share one Viper field (N=1..5: 6, 13, 57, 346, >900 s).

Setup: this workstation, C23 ONLY (c++20 not run), direct Silicon with the tool's arguments (`-Xss128m --numberOfErrorsToReport 0
--numberOfParallelVerifiers 16`), 2 at a time through memrun, limit 900 s; load 18-42 on 32 threads (other sessions), one run
each unless two are given. Scripts, programs, texts, outputs: `build/s20/s2/il-analyst-T/` (gen.py, emit.sh, forms.py, worker.sh,
p/, tx/, out/, results.tsv). Base and e1 texts from the frozen builds through the regeneration hook.

| program (p/*.c) | base | rule D (e1) | F1 one row, leaf reads as triggers | F1b one row, element slot | F2 rows, leaf slot trigger | F3 ground conjuncts |
|---|---|---|---|---|---|---|
| w1: `v[i]=z`, 1 int leaf | 6 | 7 | - | - | - | - |
| w2: 2 leaves | 13 | 13 | - | - | - | - |
| w3: 3 leaves | 57 | 65 | - | - | - | - |
| w4: 4 leaves | 346 | 526 | 419, 537 | not run | 601 | 459 |
| w5: 5 leaves | >900 (not measured beyond) | not run | - | - | - | - |
| s4: 4 single stores | 179 | 123 | 204 | - | - | - |
| p2of4: 4 leaves, 2 stored | 141 | 126 | - | - | - | - |
| m22w: 2 int + 2 long, `v[i]=z` | 50 | 52 | - | - | - | - |

Not run: s1, s2, s3, s5, w5 e1, F1b/F2/F3 on s4, F-forms on w3/m22w, any second run except w4 F1.

**Pins and wrong twins [R]:**
- F1: loop_below_index 7 s, loop_below_whole 23 s, loop_below_nest 13 s, all "finished verification successfully".
- loop_below_whole also verifies with F1b (20 s), F2 (20 s), F3 (22 s); so Viper takes the slot trigger.
- F1, own wrong twins that KEEP the rows: idx_wrong_below (`check(v[0].x == 1)`, 8 s) and idx_wrong_written (`check(v[1].x == 0)`,
  7 s), each 1 error at the assert (p/idx_wrong_*.c:23; tx/*.F1.vpr:132).
- tests/memory/negative/loop_below_index_wrong.c fails (10 s, 1 error at the check), BUT it has no rule-D row (the store through
  `q` excludes the leaf), so its F1 text is byte-identical to e1: it says nothing about a form.

**Readings:**
- [R] Field, not leaf: m22w (4 leaves, two Viper fields `v_int`, `v_long`; tx/m22w.e1.vpr rows) takes 50 s against 346 s for w4.
  [I] the count that matters is leaves per Viper field (one pair of types, one run each).
- [R] Rule D / base here: w3 1.14, w4 1.52; on clang4 (orchestrator, orch/time/*.tsv) w4 1.9 and 2.0. On s4 no cost seen (123 vs 179;
  clang4 232/238, 196/196). F1 / base on w4: 1.21 and 1.55 (the second at load 39); F3 1.33; F2 1.74.
- [I] F3 has no quantifier and is still above base, so the cost is likely not the quantifier's shape alone.
- [R] Noise is large: w4 F1 419 s and 537 s on one identical text; s4 e1 faster than s4 base. No single ratio above decides.

**What I would build (5 lines):**
1. Rule D with its rows as they are (e1): no new form has a shown gain, and F1 would cost an emitter and lint change.
2. Do not take F2 (601 s) or F3 (needs a literal N, and is not near base either).
3. If the owner's limit (1.5 times or 10 s) must hold: cap rule D by stored leaves per Viper field of one array, at 3 (w3: +8 s); that is a rule-text change, so it is the orchestrator's and the owner's.
4. Tell the owner separately: the base already has no answer in 900 s for 5 `int` leaves under `v[i] = z`, with or without rule D.
5. If F1 is wanted, it needs a quiet-machine A/B (w4 base/e1/F1, two or three runs each) first.

Counsel calls: none. No file under src/ or tests/ touched. Processes: none of mine left (ps at 14:47Z showed only s19's java).
