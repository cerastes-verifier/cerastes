# Re-read L (M4.7 session 5): the lint fix for Re-read N2's B1 and S1

**Verdict: 0 blocking, 0 should-fix, 4 notes. B1 and S1 are closed, and nothing is loosened for a plain instance.**

**Blocking list: empty.**

W = /home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.7, P = /tmp/claude-1000/s/390942999864/scratchpad/audit-l.
- Object: W/scripts/lint_viper.py, sha256 3df9243505de..., the same at 18:45Z and 18:57Z. I linted a frozen copy of it.
- All mutant runs use the text rules without a map and with the token-level check off, as `test_lint_viper.py` does, unless marked CLI. No Silicon run.

## 1. B1: closed [R]
- **The 48 survivors:** all refused, 20 with "stands 2 times" and 28 with "no unit's own". N2's `wrong_guarded.vpr` and `wrong_unguarded.vpr`, with their maps, now give 1 problem each; `wrong_orig.vpr` gives 0.
- **The rule** (lint_viper.py:7265-7360) now counts instances over a place like plain ones. It covers each whole `requires` or `ensures` list, on any clause line, in the form the nullability asks. `lint_place_lists` counts the cell's atoms and the instance.
- **Other spellings:** 3163 mutants of `filter`, `nonnull` and `create_destroy` (`P/mutl.py`), 10 survivors, all one layout (note 1).
  - Amounts: `acc(x)`, `write/2` twice, `1/2` twice, `1/1`, `none + write`, `wildcard`.
  - Guards: sides swapped, `!(v == null)`, nested, `?:`, `let`, `forall`, `[A, B]`, `old`.
  - Conjoined with a pure fact, before or after it, or inside the guard.
  - Another term: `p_q == n.v` and then the liveness or the whole unit over `p_q`; `loc(block_of(v), -2)`.
  - Doubled: the cell, its flag, its liveness, the instance, the whole unit; also the pointee's token and member cells.
  - Position: first, last, after `decreases`, on a pure line, on the unit's line, between the cell's atoms, and in the list without the instance.
- A second `Perm` formal over the cell's liveness: 12 of 12 refused.
- N2's batches `b`, `c` and `d` re-run: the only survivors are the classes of N2's notes 1, 2 and 4.
- **The new mutation class bites:** `place-live-line` gives 84 mutants on 7 files, 0 accepted. Under the lint before the fix it gives 64 on the 5 files that lint clean there, 56 accepted.

## 2. S1: closed, and the exemption is exact [R]
- **What it exempts** (lint_viper.py:8986-9011): one line, the first `requires` of `pg_X__wf`, only in a unit with a `GB_` declaration, and only if its atoms equal those of `program_start`'s first `ensures`. `lint_globals` separately pins both lines to the facts it derives from the globals' rows.
- `pred_place_cells` now lints clean. So do 5 new probes with a getter: beside a pointer global; with scalar, structure and array globals added; beside a string literal, with and without a global; and beside a `const` table.
- **716 mutants** of the exempted lines in 4 of those units (`P/muts1.py`), changed in the getter's check alone, in `program_start` alone, in both, or everywhere.
  - They include `false`, a wrong length or liveness location, negation, `||`, `==>`, extra conjuncts, a second clause on the line, dropped, doubled or moved lines, and a second `program_start`.
  - 32 survive, all the same formula (extra parentheses, or `-2` for `(-2)`). No false or unproved statement stands there.
- The comparison uses `norm_viper`, which drops grouping. That is harmless here: every fact is an `==` or `!=` between non-boolean terms, so no regrouping type-checks. [I]

## 3. Plain instances: nothing loosened [R]
- All 463 files of N2's plain batches (`mut/p`, `p2`, `q`), base lint 93c75ed0 against this one.
  - Base refuses and new accepts: **0**.
  - Both refuse: 359. Only the new one refuses: 18. Both accept: 86.
- The one new skip in the plain rule (the cell's `owns(*n)` atoms) applies only in a list that holds a place instance, and there `lint_place_lists` refuses any plain instance. [I] The 6 mutants with both kinds in one list are refused. [R]

## Notes (none from this fix)
1. **A clause on the line of the opening brace** (`requires X {`) is invisible to the text rules, because `clause_texts` (lint_viper.py:1806) stops at the line before the brace. It is older: the base lint accepts it too on a plain program. The real gate refuses it: through the CLI with the token check on, all 10 survivors, and `requires false {` in a getter's check, are refused ("a clause that does not end its line", or Silicon's parse error).
2. **`requires false` in the definition check `f_..__wf` of an ordinary method passes** both base and new, which would make that check vacuous. It is the same class as N2's note 2. A getter's `__wf` does refuse it.
3. A tagged `inhale` or `assume false` with any reason text passes both lints in a plain method.
4. `test_lint_mutate.py` names no `place-*` class, so a generator that stopped producing mutants would not turn a test red. The new cases in `test_lint_viper.py` cover the rule itself.

## Not run
- N2's batches `a` (3373) and `s` (2610) against this lint; `test_lint_viper.py`, `test_lint_mutate.py`, `check.sh`, `viper_mutate.py`; C++20 Viper.
- The lint-owner's logs show his suites finished OK: 2849 tests in 6 shards, and 129 in `test_lint_mutate`. I read the logs only.
- `lint_mutate.py` prints "14 ROWS NOT READ" on my 7 files, with either lint. I did not look into it.

## Process
- Batches ran with 4 processes, at times with one short extra Python process beside them. None is left running.
- I wrote nothing under W. This text is the report: there is no report file, only scripts and results in P (tmpfs; copy what is to be kept).

