# lint-owner report 1 (M4.5e1f s1, Step 0: T-L's reading)

Done 2026-12-26 (about 22:58Z to 23:15Z). Read only: no file under W/scripts changed, nothing built, no lint, test
or verifier run, no counsel call. Written: S/t-l.md, S/lint-owner-state.md, this file.

The full result is S/t-l.md. In short:
1. Survey rules: line numbers right. One view (statement blanked, `perm(F.f)` put back in the binding) lets every
   row rule read the base text; the amount grammar needs no change. Two details beyond the survey: `unviewed`
   (read by `lint_fn_cells`) must be taken after the view, and the kept walk needs a post-check because the view
   hides a statement in a step. Missed walkers of a call's rows: `_row_before`, `_offset_amount_windows`,
   `call_row_site_counts` (all fine under the view).
2. `lint_least`: parse, regenerate the canonical line, compare; group + next binding to a `Perm` local; marked row
   before the first call; `lm`/`lw*` swept over the whole file; default deny in `lint_vpr`.
3. Accepted wrong texts: all sound (false alarms at most); none cuts a path. Table in t-l.md section 3.
4. Battery: every mutant expected refused, the moved-`var` one included (stricter than the plan's T-L table row 3).
5. Tests: the plan's pins, plus **`test_viper_tokens.py` 346** (`inhale false` lines feed the listing-limit test;
   it would fail once `inhale` is in the table; `assume false` keeps its meaning): needs the orchestrator's word.

Not checked: the test suites (whether another tagged-inhale test gains a second problem); T-S's edited files (one
base Viper so far, t-s/scalars: its amount, first-slot and marked-row text fit section 2; element atoms, reads-site
array parts and guarded atoms are read from lower.cpp, not from emitted text); Part C's
struct-element copy form (T-C).
