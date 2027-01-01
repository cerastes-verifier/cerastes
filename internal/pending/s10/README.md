# S10 Security evaluation: what is kept here

- `planning/`: the surveys and cold reads behind the plan (`.claude/plans/s10-security-evaluation.md`).
- `tools/`: the bench (`attack.py`, `sweep.py`, seven controls; README). It runs the frozen build, `build/s10/frozen/eval/` of the worktree `s10` on the owner's Mac (README there; recipe: `s1/tools/make-frozen.sh`).
- `dossier/`: one map an area (A1 to A6, `common.md`), at the lines of `16b59a7724`.
- `eval/<area>/`: A1 to A6 and the reserve areas R1, R2: `ledger.md` (every hypothesis with its outcome and program), `state.md`, `handback.md`, `findings/` (claim, cause, program, twin), `programs/`, `confirm*.md` (the Opus round) and `confirm-programs/` (its programs).
- `corpus/`: CH2O's 296 undefined programs (named by path and commit, not copied) and 59 ports from Safe C: `table.md`, `confirm.md`, `findings/`, `ports/`, `safe-c-index.md`.
- `s1/`: session 1's reports, briefings, process tools for macOS, state log, `status-long.md`, `owner-cleanup.sh`.

The confirmed findings are `internal/cerastes_bugs/0001` to `0018`; what is to be done with them is `internal/notes/s10-fixes.md`. **Paths under `build/s10/` in these files** (kept Viper, logs, auditors' scratch) were deleted at the close, but for the frozen build: run the program again with `attack.py`.
