# lint-owner report 2 (M4.5e1f s1, Part A's lint), 2026-12-27T01:28Z

S = build/m4.5e1f/s1. Counsel calls: none. No commit, no verifier run but one (two Silicon runs, below).

## The three Audit L fixes: NOT STARTED
The message asked not to start above about 330k tokens of context; mine was 383k (read from my transcript's usage).
`lint-owner-state.md` holds each fix with its lines, twins and the checks a fresh agent has to run. scripts/ is
unchanged since 00:15Z (before the 00:34Z audit snapshot).

## Built (record 0081 item 7 (1) to (3))
- `scripts/lint_viper.py`: `lint_least` (parse, write the line again from its parts, compare; group and binding; marked
  row before the first call; names swept over the file), view, kept-walk post-check, `least_default_deny` over the
  file as written. The view is also applied for the type witness's measure and the table variants' grouping
  (`lint_vpr`, `_lint_vpr_variants`), which t-l.md did not say: else they read the binding's line in other text.
- `viper_tokens/allowed.txt`: `kw inhale`.
- The orchestrator's addition: `element_row_at_offset` (13631). The lint refused main's own text for `reads(p[i])` over
  a structure with an array member (the offset form with an inner binder). Audit L's S1 is about it.
- Tests: `LeastStatementTests`, `ElementRowAtOffsetTests`, `InhaleTests` (the planned rewrite), test_viper_tokens.py's
  pins (346: `assume false`, as decided), `lint_mutate.py` `least-*` (20 classes) and `LeastClassTests`,
  `testdata/least/` (the lowering's own output, byte-identical to T-S's; maps' paths cut), `S/tools/lint_battery.py`.
  No other existing expectation changed.

## Checks (all on the code as it stands)
| check | result | log in S/lint-owner/ |
|---|---|---|
| test_lint_viper.py, whole | 3187 OK, 2750 s (loaded before the last edit, a fast path in `least_default_deny`; the 41 least, inhale and element tests OK after it) | test_lint_viper.log, t5.log |
| test_viper_tokens.py, whole | 126 OK, 1 skipped (run before the element edit; the table unchanged since) | tok.log |
| test_lint_mutate.py | `LeastClassTests` 2 OK; **the whole suite not run** | t2.log |
| lint over S/a1/vpr | 17326 files clean | lint-corpus.log |
| lint over S/il-analyst-T/st | 5541 files clean | lint-st.log |
| battery, 12 shapes (c23) | 12 controls clean; 103 rows, 2812 mutants, 0 clean | battery-ts.log |
| battery, 8 new tests + element_array (c23) | 9 controls clean; 2828 mutants, **2 clean** | battery-tests.log |
| weaken.py (each check weakened must fail a test) | all killed but 3 equivalent (LEAST_LINE_RE fullmatch to match; element: one binder, same term) | weak-*.log |

## The clean mutant (Audit L's S2)
`call-dropped` on range_least_loop_body.c23.vpr, both statements (one mutant twice): with the lend's call gone, the next
method call in the loop body, `f_abort__4()`, is taken as the row's call. Silicon on it: refused, `(v_r__3 == 1 ? 1 : 0)
!= 0 might not hold`; on its smoke probe: `!(t__7 > 0)` reported (no path cut). S/lint-owner/clean-calldrop/.

## Processes
None of mine left running. One battery run was stopped by me early (by pid), restarted on the c23 files.
