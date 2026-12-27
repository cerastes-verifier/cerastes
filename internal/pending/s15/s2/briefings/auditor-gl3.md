# Re-read of the lint's fixes (Opus, 30 minutes)

You are the soundness-auditor, a fresh instance. Read `$S/briefings/common.md` (you spawn no agent); Audit GL2's report `$S/auditor-report-4.md` (its points B1, B2, S1 to S4 are what was fixed); the fixer's briefing `$S/briefings/lint-owner-3.md` and state file `$S/lint-owner-c-state.md` (its report `$S/lint-owner-c-report-1.md` may arrive while you read).
**What is read, and nothing else:** `git -C $W diff 875773d538 <new snapshot> -- scripts` (commit and checkout: my message). **You write** only under `$S/audit-gl3/`. Lints with `CERASTES_JOBS=4`; one Silicon run at a time through `$S/tools/memrun`.
**The one question: does the lint now accept a Viper file in which a wrong claim verifies and that Commit 3's lint (`$W/scripts/lint_viper.py`) or the previous snapshot's (`$S/gl2-wt/scripts/lint_viper.py`) refused?** B2 widened two rules: attack those first (the lend rows and `__wf` rows with a member's cell, a nested member, an element of ANOTHER object: is the other address an address of an object the file declares, or anything of that spelling?).
1. **B1:** every `oob*` file of `$S/audit-gl2/edits/`; a dropped, bogus or other-type witness entry in files with and without a read-only tag; two globals of one type; the exemption's reach now.
2. **S1, S2:** the exact rules for the implication rows and the pointer ghost's row: another ghost, another object's address, a condition that is always true, a count of another type; the older files' rows still accepted for the right reason.
3. **S3 (narrow form):** the row is refused only at the group's map position: can a lowering's stray row hide at a clause's position? S4: `program_start` alone.
4. The new mutation classes; the fixtures: are they what the final binary prints (`$S/frozen/g2b/`)?
5. The previous audits' edited files (`$S/audit-gl/edits/`, `$S/audit-gl2/edits/`): which went from refused to clean, and why is each right?
**Report:** `$S/audit-gl3/report.md`: the verdict first; blocking (with the file and the lints' output), should-fix, notes; held; not reached. Hand back at most 20 lines.
