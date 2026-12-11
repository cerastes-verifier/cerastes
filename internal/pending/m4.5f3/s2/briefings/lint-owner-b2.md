# lint-owner #2 (a fresh instance), M4.5f3 session 2: Audit B2's lint fixes

Read first: `build/m4.5f3/s2/briefings/common.md` (rules; **your share: 1 verifier run**); your predecessor's
briefing `build/m4.5f3/s2/briefings/lint-owner-b.md`, its state `build/m4.5f3/s2/lint-owner-state.md` (take it over)
and report `build/m4.5f3/s2/lint-owner-report-2.md` (every Part B rule, its shape, twins and battery); **Audit B2's
report** `build/m4.5f3/s2/auditor-report-3.md` (Part 2 and its issues 1 to 3; its probes and mutants under
`build/m4.5f3/s2/audit-b2/`: `w/`, `lint/m/`, `corp/`, `r/`). Files: `scripts/lint_viper.py`, `scripts/test_lint_viper.py`,
`scripts/testdata/`. Reports: `build/m4.5f3/s2/lint-owner-report-3.md`. The base lint: `git show 7deedf9e:scripts/lint_viper.py`
(also `build/m4.5f3/s2/lint-owner/backup/`).

1. **Issue 1 (must fix: an old refusal weakened).** The `__wf` framing rows (`lint_viper.py:8545-8563`, the key
   `(line, conjunct, old or not, application text, guard text)`) now count one row per distinct application within a
   conjunct; the encoder writes one row per OCCURRENCE of an application in the C contract (Audit B2's `w/w1*`, `w2`,
   `w3`, `w4`, `w6`, `w8`), and the base lint required that, so a file with a reachable row deleted (`w/w1d_int_only_
   empty_body.c`, `lint/m/w1d.drop2/`) is refused by the base lint and accepted now. Restore the per-occurrence count;
   treat as one only the exact case the encoder writes once: the guard copy of a `pure` application's
   `sq_in(X, lo, hi) ? pf(X) : d` (`seqb_stack_reverse.vpr:114`, `315-317`), identified positively. Twins: the auditor's
   `w1d.drop2` and the seven `wd.out` deletions refused; every real file still clean.
2. **Issue 2 (small).** The value-clause rule (`:5336-5365`) admits a length against another length or a negative
   constant; record 0074 item 3 and the reader allow a length against a non-negative integer constant only. Narrow
   it; twins `lint/m/V04_*`, `V04b_*` refused.
3. **Issue 3 (fail closed; take it only if it fits by 05:30 UTC, else say so):** the getter-value rule
   (`_seq_value_ok` at `:7884`, `_guarded_unit_problem` at `:7827`) refuses 10 of the auditor's 95 real programs
   (`corp/lint.out`: the nested application as `sq_cat`'s first argument or inside `sq_take`, `sq_drop`, `sq_at`; a
   condition or arithmetic on a leaf; a `bool` payload; a scalar pointee; two leaves under a condition). Admit each
   shape the encoder writes positively, with twins; what is not done goes to the handoff with its list.
4. **The gate again, once, after the last change:** the lint over `build/m4.5f3/s2/b3/vpr` and
   `build/m4.5f3/s2/b3/selftest2/*.vpr` (0 refused), over the auditor's `corp/` real files (report which are refused),
   `test_lint_viper.py`, `test_lint_mutate.py`, `test_viper_tokens.py` with `CERASTES_TOKEN_CORPUS=build/m4.5f3/s2/b3/vpr:build/m4.5f3/s2/b3/selftest2`,
   and the `srcmut2` battery on every changed rule. Report 3, hand back. If your context nears 330k tokens, write the
   state file and hand back at a rule boundary.
