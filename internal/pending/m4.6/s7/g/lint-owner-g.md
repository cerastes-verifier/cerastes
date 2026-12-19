# lint-owner-g (M4.6 session 7): close the lint's grouping hole (question 654)

Read first: `$S/briefings/common.md` (S = `$W/build/m4.6/s7`). Role `lint-owner-g`: report
`$S/lint-owner-g-report-<k>.md`, state `$S/lint-owner-g-state.md`, scratch `$S/lint-owner-g/`. **Machine share: 1
verifier run (the lint's token stage is a JVM: `CERASTES_JOBS=1` always).** Your files: `scripts/lint_viper.py`,
`scripts/lint_mutate.py`, `scripts/test_lint_viper.py`, `scripts/test_lint_mutate.py`, `scripts/testdata/`,
`scripts/viper_tokens/` and its test, `scripts/lintcmp.py` if a proof needs it. Nothing else. Another lint-owner
(`lint-owner-m`) is writing a design for Part M's lint rows at the same time and reads `lint_viper.py`: it does not edit
it; Part M's lint code starts only after your change is committed.

**Why.** The lint (record 0067) is the only independent check of the rows the encoder writes under a trusted contract:
if the encoder ever wrote a wrong trusted row (an assumption), the lint is what refuses the program. Several rules
compare a trusted row against the expected text through `norm_viper`, which drops grouping parentheses, so a row whose
parentheses moved (`forall k, j :: (A && B) ==> R` written `A && (B ==> R)`, which as an `ensures` states `A` of every
`k`: false, so everything after it verifies) compares equal and is accepted. Commit 8 closed it for every counted heap
view (`array_view_problem`: compare the raw conjuncts after `_flatten_and` against the emitter's own text, whitespace
aside). The owner chose (a) in question 654: close the rest now. Read
`internal/pending/m4.6/s6/h/lint-owner-h2-report-1.md` (all; section 5 is your starting map) and `internal/questions.md`
question 654.

**The work** (about 2 hours; report at 2 h 30 min whatever the state):
1. **The three known families** (report section 5): (1) `alloc_struct_*` two-binder rows in `struct_allocation_problem`
   (array-leaf and matrix-member rows); (2) `copy_arr_<t>` in `array_allocation_problem` (`norm = norm_viper if copy
   else _exact`: give the copy `_exact` or the raw-conjunct comparison); (3) the one-cell views' first clause
   (`expected_first` in `view_problem`). Fix each with the exact comparison Commit 8 uses (or `_exact`), so the 373
   `clause-regrouped` mutants of the survey are all refused. Rerun that survey (`lint_mutate.py --classes
   clause-regrouped --scope trusted` over every `scripts/testdata` file with a map): 0 accepted is the target; list any
   accepted mutant with its reason.
2. **The other sites** (`grep -n "norm_viper(.*) [!=]= norm_viper(" scripts/lint_viper.py` and the `in`/`not in`
   sites; `program_start`'s rows; the prelude functions' fixed text): for each site that compares a **trusted** row
   (a bodiless method's `requires`/`ensures`, `program_start`, a prelude block, a fixed text) decide by a probe whether a
   regrouping (R1, R3, and a moved `||` grouping) is accepted; fix each accepted one the same way. A site whose
   normalization is needed (it reads a suffix, builds a message) keeps it beside the exact comparison, as Commit 8 did.
   Positive identification: the fix makes a comparison stricter, never looser. A site you cannot close in the time is
   listed with its probe and why.
3. **Twins and mutation classes:** each closed family gets in-process tests in `test_lint_viper.py` (the regrouped
   row refused, the emitter's own row accepted) and a mutation class in `lint_mutate.py` with its `test_lint_mutate.py`
   case, as Commit 8's `av-*` classes; run each class against the base lint (a copy of the tip's scripts:
   `git -C $W archive 506c145d scripts`) to show it is not vacuous (the base accepts its mutants, yours refuses them).
4. **Proofs** (all with `CERASTES_JOBS=1`, final code): `test_lint_viper.py`, `test_lint_mutate.py`,
   `test_viper_tokens.py` (with `CERASTES_TOKEN_CORPUS` naming the base regeneration and self-test outputs below),
   `test_lintcmp.py`; `lint_viper.py` over `$S/base/st/*.vpr` and over `$S/base/vpr` (the base self-test and the base
   regeneration of every test, written by edg-backend-base; `$S/base/DONE` says they are in: until then work on 1 to 3):
   0 refused; `lintcmp.py --base <archive of 506c145d> --new $W scripts/testdata`: 0 newly refused files.
   **If a real file (an encoder output) is refused by the stricter comparison**, that is either a lint fix that is
   too strict (the emitter's own grouping differs from your expected text: fix the expected text to the emitter's) or a
   real encoder row that is wrong: a STOP, report it with the file and row.
5. Report: what changed per site, the mutant counts before and after, the proofs' numbers, the list of sites left with
   reasons. The orchestrator cuts a snapshot for a 30-minute audit read before the commit.
