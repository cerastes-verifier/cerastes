# S21 (record 0087), what session 1 left (2026-12-30)

| Folder | What | Waits for |
|---|---|---|
| `f3/` | F3 (record items 1 and 2): code, 86 tests, reports, programs. Not committed: right programs that verified before are refused | session 2: one repair and one audit (the owner's answer to 2308 is in its README) |
| `f4/` | F4 (record item 3): code, 20 tests, reports, programs. Not committed, for the same reason | session 2, after F3: one version and one audit (the owner's 2310 (a)) |
| `lint/` | `2L.patch`: the lint of F3 and of the first F4, on top of `6c2ac6d9fa`. On `288adb303d` it needs a three-way merge: `git apply --3way` (both sides add to `lint_mutate.py`, `test_lint_mutate.py`, `test_lint_viper.py`) | F3 |
| `part3/` | F5 (record item 4), written and not audited | F3 |
| `tools/` | the session's tools (`tools/README`, `tools/LANE.md`); `unlive.py` is the row's inverse tool | – |

Reports here: `auditor-report-1.md` (Audit I: E21 and E4), `-3` (E21's fix), `-4` (the joined rows with E4), `-2` (Audit O, Fable: Part 2), `-5`, `-6`, `-8` (F3's three re-reads), `-7-lint` (Audit OL); F4's two in `f4/`; `advisor-report-1.md`; `counsel-report-1.md`, `-2.md`, `-3.md`.
Paths in the reports: S = `build/s21/s1`, of which the close keeps only what `internal/notes/s21.md` names. The snapshots p2 to p6, f4 and f4b were local refs, deleted at the close: the patches hold what matters.
