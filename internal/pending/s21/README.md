# S21 (record 0087): what the row's two sessions left (closed 2026-12-31 UTC)

In the code: E21 and E4 (item 5), F5 (item 4) and the hole of question 2314 (item 7). Everything here is evidence, or work that went to M8.

| Folder | What | For |
|---|---|---|
| `f3/` | F3 (items 1 and 2), five builds; the last is `f3b-src-tests.patch` on `cd51b9deca`'s parent, with 86 tests, reports and programs. Not in: right programs that verify today are refused (`auditor-report-12-f3b.md`) | M8 (2312): `internal/notes/m8.md`, "From S21" |
| `f4/` | F4 (item 3), three versions; the last is `f4d-src-tests.patch` on `288adb303d`. Not in, for the same reason (`auditor-report-11-f4d.md`) | M8 (2311) |
| `lint/` | `2L.patch`: the lint of F3 and of the first F4, on top of `6c2ac6d9fa`; the rules for `lpb_`/`lob_` are in the tree since F5, in another form | M8, with F3 |
| `part3/` | F5 and item 7: the builders' and test writers' reports, the audits `auditor-report-13-f5a.md` (it found the hole), `-14-r2.md`, `-16-r4.md`, `-17-r5.md`; `programs/p5`, `audit-p`, `audit-r`, `audit-r3`, `audit-r4`. `part3-src.patch` and `p2-src.patch` are session 1's drafts, overtaken by the commit | the join, S10 |
| `mutation/` | the mutation lane over the row's new must-fail tests, with the scripts that pick rows by their map text | the join |
| `tools/` | session 2's tools (`tools/README`, `tools/LANE.md`); `unlive.py` is the row's inverse tool, `cmp_trees.py` compares two regenerations. `W` and `S` in them are session 2's paths | the join: `internal/notes/s21.md` |

Reports of session 1 here: `auditor-report-1.md` (Audit I: E21 and E4), `-3` (E21's fix), `-4` (the joined rows with E4), `-2` (Audit O, Fable: Part 2), `-5`, `-6`, `-8` (F3's three re-reads), `-7-lint` (Audit OL); `advisor-report-1.md`; `counsel-report-1.md` to `-3.md`; `orchestrator-state.md` (its state log). Of session 2: `counsel-report-4.md` (F3, F5 and the direction for M8), `-5.md` (before the commit), `-6.md` (before the close), `orchestrator-state-s2.md` (its state log), `auditor-report-15-lint.md` (the lint of F5 and item 7, with its re-read).
Paths in the reports: S = `build/s21/s1` or `build/s21/s2`, deleted at the row's close; the snapshots were local refs, deleted too: the commits and patches hold what matters.
