# lint-owner (a fresh test-mutator instance), M4.6 session 2: Audit BL's fixes to Part B's lint rules

Read first: `build/m4.6/s2/briefings/common.md`; `part-b-common.md`; **Audit BL's report
`build/m4.6/s2/auditor-report-4.md`** (all of it); your predecessors' reports `build/m4.6/s2/lint-owner-report-1.md`
(the rules' design) and `lint-owner-2-report-1.md` (the proof) and state `lint-owner-2-state.md`. The auditor's
programs are under `/tmp/claude-1000/s/015643771245/scratchpad/m/` and `fp/`, its candidate fix for item 1 in
`/tmp/claude-1000/s/015643771245/scratchpad/fixlint/scripts/lint_viper.py`. Role name `lint-owner-3`: report
`build/m4.6/s2/lint-owner-3-report-1.md`, state `build/m4.6/s2/lint-owner-3-state.md`. **Your files:**
`scripts/lint_viper.py`, `scripts/viper_tokens/`, `scripts/lint_mutate.py`, their tests and testdata. **Share: 1
verifier run; every lint with `CERASTES_JOBS=1`.**

Fix, each as positive identification with a refusing test (the auditor's program, cut to a test) and, where a rule is
new, its mutation battery:
1. **(blocking)** the nonzero row (and every string row the lint recognises by normalized text) must also be exactly
   one top-level implication of the emitted grouping: a regrouped row is refused, as `lint_quantified_rows` refuses it
   elsewhere (`one_top_implication`); add a regrouping twin to `StringAtomTests`, and make the proof run `lint_mutate.py
   --classes clause-regrouped` (and the other contract classes) over the string fixtures: 0 clean string rows.
2. **(blocking)** B6: the ghost passed at a call must be the temporary bound by the `str_fz_<field>` binding (case
   iii) or the case (ii) / own-parameter line **immediately above the call's rows in the same block** (no branch,
   label, `goto` or other assignment to that temporary or to the pointer temporary between them), the search confined to
   the method's body; an own ghost `sl_<stem>` must belong to the same parameter as the `p_<stem>` passed. Refuse an
   assignment to an `sl_` formal anywhere (note 6). A bound row in an `ensures` is refused unless it is the encoder's
   (note 7).
3. **(blocking)** each string call carries its rows: NEW-B, NEW-T and NEW-N for every string argument, NEW-Q for case
   (ii) and an own-parameter offset, NEW-P before every `str_fz` binding (the il-analyst's text in
   `build/m4.6/s2/part-b-vir.md` §3 and the emitted programs in `build/m4.6/s2/b1/vpr/tests/memory/str_*`); a call
   missing one is refused.
4. **(should-fix, false refusal)** a plain `assert` of a cell compared with 0 that mentions no `sl_` formal and no
   string temporary is an ordinary user `check`, not a string row (the auditor's `S/fp/fp.cpp`: `CERASTES_CHECK(buf[i]
   == 0)` with no string, and `CERASTES_CHECK(s[i] == 0)` in a string function, both verify and must lint clean); only
   a row that names the string's ghost is held to B5's string-row rules.
Then the proof: the lint over `build/m4.6/s2/b1/vpr` and `build/m4.6/s2/b1/selftest/*.vpr` (0 problems), the auditor's
`fp.vpr` clean, every auditor program of items 1 to 3 and 6 refused, `test_lint_viper.py` (whole), `test_lint_mutate.py`,
`test_viper_tokens.py`, the token-corpus test. A newer regeneration (with the encoder's latest fixes) may be named to
you while you work: then lint that too. Report outcome first; each rule change with its reason. If your context passes
about 330k tokens, write the state file and hand back.
