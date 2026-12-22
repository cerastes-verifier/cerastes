# Audit LA (S11 session 1): the lint's diff of Part A (30 minutes)

You are the soundness-auditor, a fresh instance. Read first `$S/briefings/common.md` (S =
`/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/s11/build/s11/s1`). You read `git diff cd75cad7 0d4543c1d8d0ba0cff6e4ae70d17581f724a7783 --
scripts` in the audit worktree `$S/audit-la-wt`. Probes and your report go to `$S/audit-la/`; the report is
`$S/auditor-report-LA.md`. **The oracle is the base lint**: `$S/base-wt/scripts/lint_viper.py`. Every lint run with
`CERASTES_JOBS=1`; Silicon runs only if a question needs one, one at a time.

**What changed: two things.** (I) An admission in `loop_place_guard_problem`: the guard conjunct `!(G && block_of(X) == block_of(B))` after the token ghost, X a pointer formal, G exactly the guard under which the `requires` states the range atom over X; and beside it a tightening (the bare form is refused where every range atom over X has a guard). Reason and proofs: `$S/lint-owner-b-report-1.md`. **The admission is the part that can weaken: read it first.** (II) One rule, `lint_cell_place_chains` (`scripts/lint_viper.py`), its tests (`CellPlaceChainTests`), a fixture
(`scripts/testdata/s11/`). It exists because table T-L of the plan (§2) says: a mutant that lints clean and lets a must-fail
program verify needs a rule. In a user invariant's read chain the arm of the new cell place is guarded by `!tk_<tag>`; a value
arm turned off while its framing disjunct stays on makes the chain yield the dummy constant 0, so a user clause that is false
about the cell and true about 0 proves (`$S/lint-owner-report-3.md`; the pair
`tests/memory/negative/heap_array_loop_cell_invariant_about_zero.c`).

**Questions, in this order:**
1. **Does the diff weaken anything?** Any file the base lint refuses and the new lint accepts (it should only add).
2. **What does the rule let through that it exists to stop?** Its stated limits: conditions are compared per method, not per
   loop; clause (iii) asks for the value arm only of a read that has a chain (the strict wording refused 4 correct lines of
   `heap_char_loop_local_array.c`). For each: a mutated real file (from `$S/a1/vpr`) on which the rule is silent and a wrong
   program verifies would be blocking.
3. Is it positive identification, and is it rightly a gate (G) rule under record 0067
   (`internal/decisions/0067-viper-lint-row-rules-frozen.md`), not a new row rule?
4. Can it refuse a correct program's text the corpus does not hold (two loops; nested loops; a stepped pointer `hb_`; two
   pointers of one type; `char` and `int` together)? That is a false alarm of a build gate: should-fix.
5. The battery `$S/tools/lint_battery.py` and its table (`$S/lint-owner-b-report-1.md`): is each clean mutant's
   classification right (the sound base text; nothing changed; refused by Silicon at the entry)?
6. Do the tests fail when the rule is off or weakened?

**Report:** the verdict (passed / passed with should-fix / blocking), findings with evidence, what you did not check. Hand
back the path, the verdict and the blocking list. Never call the advisor.
