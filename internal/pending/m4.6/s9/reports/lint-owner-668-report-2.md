# lint-owner-668 report 2 (M4.6 session 9): the lint on the real emitted Viper of question 668's fix

## Outcome
The real emitter's text is exactly my fixtures' text. 0 refusals, no change to any file after report 1 (so the auditor's `audit-ql.diff` needs no re-read for this message). All with `CERASTES_JOBS=1`, no Silicon, frozen binary `$S/frozen/q0/` (S = build/m4.6/s9).

## 1. The real emitted Viper, linted [R: commands]
- `python3 scripts/lint_viper.py $S/il-analyst-668b/lend` (the 98 heldgroup_lend tests, both modes, 196 files): `lint_viper: 196 files clean` (`$S/lint-owner-668/q0-lend.out`).
- `python3 scripts/lint_viper.py $S/il-analyst-668b/st/mc_*.vpr` (the 47 mc_* self-test cases): `47 files clean` (`q0-mc.out`).
- Not vacuous: in-process `lint_held_lends` over those 196 + 47 + the 8 probes of `il-analyst-668b/q/`: 251 files, 214 hold chains, 332 chain lines rewritten, no `lint_held_lends` problem, and no line with a term `? (write` left unrewritten outside the 657 `k[lvd]_` snapshots (0). The commonest frames: `t__N := chain`, `assert none < ((chain) / 2)`, `assert ((chain) / 2) < write`, `assert perm(..) >= ((chain) / 2)`, call arguments `f_set__N(v_p__0, (chain) / 2)`, the `reads` least with cell chains: all inside my five frames.

## 2. Fixtures against the emitter
I regenerated the 20 probes of `scripts/testdata/q668_lends/` with `frozen/q0/cerastes verify <probe>.c --cerastes_verify_selftest=silicon_timeout --keep-vpr=...` (`$S/lint-owner-668/regen/`, `pairs.txt` lists fixture and probe; `h1_ro_and_lit.c` and `c8` included). Every `.vpr` and every `.vpr.map` is byte-identical to the fixture I had built by hand (0 differing lines in all 20, maps included), including the printer's parentheses (c2's operand form, which I had normalised by hand), the two-group chain order (read-only global then literal) and the 670 local copy `v_r__3`. So the frame and the parentheses of the emitter do not differ from my fixtures; nothing to replace, `plain_lines.json` stands (those lines are the baseline's own).

## 3. Re-runs
`python3 -m unittest test_lint_viper.HeldLendTests test_lint_mutate.LendClassTests`: 20 tests OK (19 s). The 3168-mutant run and its ablation (report 1) are on text identical to the emitter's, so they stand; not repeated.

## Changes after report 1
None in `scripts/` (only new scratch under `$S/lint-owner-668/`). Still open from report 1: the whole-file runs of `test_lint_viper.py` (35 min) and `test_lint_mutate.py` (6 min) after the last edits belong to the closing check; the question whether the context frames of `_held_lend_context_ok` stay (they accept every real emitted line).
No process of mine is running.
