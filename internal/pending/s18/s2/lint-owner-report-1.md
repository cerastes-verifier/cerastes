# lint-owner report 1, S18 session 2 (final, 2026-12-27 23:31Z)

**Outcome: the lint half of Part U is done and all its checks are green. No decision needed.** W = the s18 worktree.

- [R] `scripts/lint_viper.py`: a chain head may begin with one condition (`chain_head_condition`, `chain_condition_problem`: `v_` variables of the method, integer literals incl. `(-N)`, `null`, `true`, `false`, `(!E)`, `(E op E)`; the emitter's spelling only). Variable blocks and the block before a hand-over refuse one. A kept walk's head refuses one (`_kept_head_conditions`): a conditional step cannot stand there, so `_kept_head_unfolds` never counts one. Docstring says the lint cannot see that `C` is the right one.
- [R] `scripts/lint_mutate.py`: class `chain-condition` (in `CHAIN_CLASSES`).
- [R] Tests: `ChainConditionTests` (test_lint_viper.py), `ChainClassTests` (test_lint_mutate.py). Fixture `scripts/testdata/predicates/chain_cond.{c,vpr,vpr.map}`: unedited output of the Part U build of 16:11 New York.
- [R] Whole suites (5 shards each): test_lint_viper 3401/3401 OK, test_lint_mutate 218/218 OK; checksums of the four scripts and the fixture .vpr the same after (`lint-owner/suites.log`). The index shows no unstaged change to them (`git status`, 23:30Z).
- [R] Changed lint over `base/vpr`: 18,471 files clean, rc 0 (`lint-owner/base-lint.log`).
- [R] `chain-condition` over the c23 pin Viper of the chain tests plus the fixture: 663 mutants, 663 refused at the line (`lint-owner/mut-cond.log`; "18 ROWS NOT READ" is the tool's row-coverage line). That run preceded the 7th form below, which the suite's `ChainClassTests` covers on the fixtures.
- [R] After Audit UL's snapshot: one more mutant form (a `v_` name the method has not, its note 3) in lint_mutate.py and its test; in the suites above.
- [R] Limit: a condition on a kept walk's `for`-step block is not refused (the text does not tell the step from the body; a `for` with no `continue` has no `l_cont` label). It costs a false `permission` at most. Said in the module docstring.
- [R/I] Left as is: Audit UL note 2 (`and_chain` recurses, about 990 nested `&&` crash the lint; fails closed, older function).
- Counsel calls: none. Processes: none of mine left (`ps`, 23:30Z); I stopped one too-slow mutant run of my own early on. Scratch copies of binaries and Viper removed.
