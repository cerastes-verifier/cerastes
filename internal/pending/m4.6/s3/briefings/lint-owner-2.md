# lint-owner-2, M4.6 session 3: the lint re-read's blocking items (QL) fixed

Read first: `build/m4.6/s3/briefings/common.md`; **the re-read's report** `build/m4.6/s3/auditor-ql/report.md` (its
probe programs `build/m4.6/s3/auditor-ql/Q/` : `n/`, `p/`, `t/`, `s/`, `enc/`, the Silicon pairs `sil/`); the
lint-owner's reports `build/m4.6/s3/lint-owner-report-1.md`, `-2.md` and state file `build/m4.6/s3/lint-owner-state.md`
(read only; start `build/m4.6/s3/lint-owner-2-state.md`); record 0067 items 1 and 17; record 0075 item 14's blocks
"The negated quantifier, as designed" and "As built". **Your files:** `scripts/lint_viper.py`, `scripts/viper_tokens/`,
their tests and testdata. Role name: `lint-owner-2`. Machine share: 1 (every lint with `CERASTES_JOBS=1`).

**Why:** the lint positively identifies every row the encoder emits, so that a lowering bug that regroups or drops a
row (which Silicon cannot see) is caught. The re-read found four shapes the lint admits that make a wrong program
verify. Fix each by positive identification (the text the printer writes, and nothing else):
1. **B1, the guard** of a negated clause: exactly one parenthesis opened by `!` (`(!X)`), closing where the guard ends,
   `X` the guard text the rule already allows; `n01` to `n06`, `n11`, `n12`, `n18` refused (`n05` and `n11`, same
   meaning, are refused too: the text is held to the printer's parentheses).
2. **B2 and B4, a top-level `?:` in a quantifier's body**, in **both** polarities (B4 is older than this session: an
   assumed clause of a bodyless trusted method misread the same way let `assert false` verify): a user quantifier's
   body is exactly one top-level implication whose antecedent is one parenthesis, with no `?` at depth 0 (the re-read's
   candidate; `one_top_implication`, as the string rows got); `n09`, `t1`, `p09` refused.
3. **B3, the antecedent `D` pinned exactly** for a negated clause: the type range over the first binder's index, and
   for each other binder its tie `q_j == offset_of(base_j) + (q0 - offset_of(base_0)) + c_j` as the lowering prints
   it; `n07`, `n10`, `n41`, `n42` refused. Then try the same for the positive rule (an assumed positive clause with a
   weaker `D` is a stronger assumption): keep it in both polarities **if** the corpus below stays at 0 refused;
   otherwise keep it for the negated clause only and report exactly what the positive form would refuse.
4. **S7, the framing row** of a quantified `ensures` in the `__wf` method: a negated clause whose body reads memory
   must have its framing row in the `__wf` method (the record's argument rests on it; `n30` refused); the positive
   form likewise if the corpus allows, as in 3.
Not changed (the orchestrator's decision): S5, a guard that reads memory or applies a `pure` function, stays refused
(a listed limit: fail closed for the project's own tests; no consumer writes it).

**Proof:** the lint over `build/m4.6/s3/base/vpr`, `build/m4.6/s3/q2/vpr`, `build/m4.6/s3/q3/selftest` (when the
edg-backend-q2's run has written it; else `build/m4.6/s3/q2/selftest` and say so): 0 refused, every message listed;
the lint tests (`test_lint_viper.py`, `test_lint_mutate.py`, `test_viper_tokens.py` with
`CERASTES_TOKEN_CORPUS=build/m4.6/s3/q2/vpr:<the selftest dir>`); the re-read's `n*`, `p09`, `t1` probes as battery
tests in `NegatedQuantifierTests` or a sibling class (each refused); weakening each new check on a scratch copy fails
the battery. Report `build/m4.6/s3/lint-owner-2-report-1.md` (exactly which conditions you added) and hand back.
