# lint-owner, briefing 3: B1, B2 and N1 of Audit L

W = the worktree, S = W/build/m4.5e3/s1, L = S/lint-owner/b3.

## Rules (`scripts/lint_viper.py`)
- **B1.** `LoopRuns` has a new field `direct`: the `assert` lines before the `while` that only blank lines, other `assert`s and a label `lh_<n>` that no `goto` of the method names separate from it.
  `_false_guard_covered` takes `direct` for the entry. `entry` and `loop_clause_scopes` are unchanged.
  The run at the end of the body stays. What makes it tight is `if kw is None or kw.group("kw") != "assert": break` in `loop_framing_runs` (only `assert` lines back from the closing brace).
- **B2 (a).** A literal `false` as the whole consequent is admitted only for the line's own quantifier (behind at most its guard) on an `assert`, or on an `invariant` line that the cover admits.
  Two choices of mine, both stricter than the briefing: `old(false)` and `old[l](false)` count as literal `false`; and on an `assert`, a quantifier in the row's CONDITION with `==> false` is refused (the row would say nothing).
- **B2 (b).** No literal `false` as a conjunct or as the whole of the condition of any `?:` under a user quantifier (`_ternary_conditions`). A condition that cannot be read as a conjunction is refused.
  A `false` in an arm stays admitted.
- **N1.** `E` in `loc(block_of(X), offset_of(X) + E)` has no `?`, `:`, `<`, `>`, `=`, `&`, `|` outside brackets (`_one_operand`).
- The antecedent rule is read before the consequent rule, so the old messages stay for the flag lines.

## Twins and mutation classes
- `test_lint_viper.py`: four tests in `UserQuantifierTermTests` (the cover's state: moved row, assignment to the bound's variable and to the root, declarations, a call, a `goto` over the row, a `goto` that names an
  `lh_` label, an assignment behind the end row; the `false` consequent per clause kind; the `?:` condition; the one-operand offset), positives beside each; one direct test of `entry` against `direct`.
- `lint_mutate.py`: `fq-false-consequent`, `fq-false-condition`, `fq-cover-moved` (row moved above the assignment, assignment behind the row, `goto` over it). 14 classes -> 17; the count pin in
  `test_lint_mutate.py` changed with them (no `expect:` line), the unframed fixture added to `FILES`, one new test.
- Weakening (`L/weaken.py`): each rule switched off turns at least one of the new tests red (9 weakenings).

## Runs (this workstation; no Silicon, no front end)
Files as in the state file's FINAL block (sha256, repeated below).

| run | result |
|---|---|
| the lint over the 2686 + 588 files of `S/k2/{vpr,st}` with `forall q/s`, `hvq_` or `hva_` | 0 refused (`L/lint-quant-*.log`) |
| the whole of `S/k2/vpr` | 17748 files clean |
| the whole of `S/k2/st` | 5615 files, 0 refused; the one "problem" is the missing MANIFEST |
| `test_lint_viper.py`, 8 shards | 8 x 405 tests OK |
| `test_lint_mutate.py`, 4 shards | 4 x 50 tests OK |
| `lint_mutate.py`, the 3 new classes over the battery's 21 files, `--expect-refused` | 99 / 161 / 3 mutants, 0 clean (`cover-moved` is reported at the invariant line, so "refused@line 0") |
| battery (`S/tools/lint_battery.py`, 21 files) | see below |
| merged with M4.5e1f's lint (`git merge-file`, 0 conflicts; its `viper_tokens/allowed.txt`) over its `g1` quantifier files | 2676 files of `g1/vpr` and 588 of `g1/st` clean (run at CERASTES_JOBS=6; e1f's blanked `inhale` lines cost no file) |

Battery: I added `E-false-literal`, `read-false-condition`, `free-offset-choice`, `cover-moved`: all refused. `E-true-literal` all refused.
Passes, none new: `D-and-false` 1 (the flag line that already holds its `false`); `D-false-spelled` and `E-true-spelled` (the listed limits); `free-root-swapped` (it changes the membership term, which is no read).

## For the orchestrator (not mine to change)
1. **Record 0082 item 11 (5) is now behind the lint**: the entry row is the one with no statement behind it; the `false` consequent and the `?:` condition are new refusals.
2. **Still admitted:** a consequent that is false in another spelling on an assumed clause, e.g. `requires forall .. ==> (x && false)` or `==> (0 == 1)`. The list of what the lint cannot check names "a guard that is
   false, or a consequent that is true", not this one. The wording should name it. (By reading of the code; I did not plant it.)
3. (b) refuses legal source text that puts `false` into a choice's condition (`(c && false) ? x : y`), like the refusal the record already lists. No corpus file holds it.

## Not run
`check.sh`, any Silicon, `test_viper_tokens.py` (no token rule changed), the base lint of e1f's corpora. No `counsel` call (0 of 3).

## sha256
```
e42a5befc1f4174bb7786b0ab8710f1d5e978cb8f2b9adf4cc1c8a85d61a77ca  scripts/lint_viper.py
b074afd8c46dc28e109007d64154e984467aeb668bec5fdc922470e59df8bdd2  scripts/lint_mutate.py
6456417cbddb4eae221a44b1824ed3513827673abaa621e393d82cf3479d222f  scripts/test_lint_viper.py
5b5964b9e9d4399d2f721f17b3d316de72db24668e269421f55db6d3856288b1  scripts/test_lint_mutate.py
```
