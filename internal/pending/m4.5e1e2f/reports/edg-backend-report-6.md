# edg-backend report 6: Task 6, the three doc drafts brought in line with record 0064 item 17 (amended 21:23 UTC), and refs/tmp/e1e2f-edg02

No box run. Read all of item 17's "The type witness" (record lines 1673 onward) first.

## Edits (worktree; uncommitted)
1. internal/encoding.md section 6, the paragraph "The type witness": now says the comment ends a METHOD's head line (after `// cerastes:result` where there is one) and that a Viper `function` (`pf_...`) gets none (question 430; the witness on function heads is
   M4.5f1's); names the `res` result name and that a `__wf` method's ghost formals get none; the lint's refusal list now reads "an entry that names no `alloc_struct_` method of the file where its group reads a table (measured, by linting the unit
   again with the allocations perturbed: question 432; elsewhere the entry is checked for its form)", plus a root that is not a `Ref` formal or result (on `program_start`, a `unique function GB_...`), and the comment on any line but the head of `program_start` or of a
   method built from C parameters; one sentence each for the combine ("no single table's run holds them all", question 433) and the bound local (question 436); and one sentence pointing at the record's "What it does not do" for the admissions.
2. doc/modules/ROOT/pages/dev/soundness.adoc: my one bullet corrected the same way (a `function` gets none; an entry naming no allocation method refused only where its group reads a type table; the comment only on the head of `program_start` or of a C-built method).
3. doc/modules/ROOT/pages/dev/testing.adoc: no change for the record (read: no sentence contradicts it).
4. scripts/check.sh: VIR_CASES_MIN 3631 -> 3644 (the only place it lives: check.sh line 106; grep over scripts, doc, internal/encoding.md found no other).

## refs/tmp/e1e2f-edg02 = c8432a3a627e123ebcc76891bbbef386433c4173 (parent 8ae0d0f2; a temporary index, not the worktree's)
`git diff --stat 8ae0d0f2 refs/tmp/e1e2f-edg02`:
 doc/modules/ROOT/pages/dev/soundness.adoc |   6 +
 doc/modules/ROOT/pages/dev/testing.adoc   |  10 +-
 internal/encoding.md                      |  18 ++
 scripts/bootstrap.sh                      |   7 +-
 scripts/box_lane.sh                       | 279 ++++++++++++++++++++++++++++--
 scripts/check.sh                          |   4 +-
 6 files changed, 306 insertions(+), 18 deletions(-)
Each of the six blobs `cmp`-equal to the worktree file (all "cmp ok"). `shellcheck scripts/check.sh scripts/box_lane.sh scripts/bootstrap.sh`: clean; `bash scripts/box_lane.sh --self-test`: ok.
check.sh in the ref runs, in this order, `python3 scripts/test_lint_viper.py` (line 86), `python3 scripts/test_lint_mutate.py` (87) and `python3 scripts/test_lintcmp.py` (88); VIR_CASES_MIN=3644 (line 106). Docs not built; check.sh not run.
State file updated; next: Task 4b (j2).
