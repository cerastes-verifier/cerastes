# test-mutator state (instance 7, session 4)

Task: audit H5 finding 1 (one line in lint_index_length_facts, twins in AuditC4OneRowTests).
- DONE: the one-line change in scripts/lint_viper.py (identical, sha256 f8659209..., to the auditor's build/audit-H5/fix copy); twins in scripts/test_lint_viper.py (AuditC4OneRowTests: test_a_two_binder_row_over_the_matrix_members_rows_block_is_refused (6 subtests), test_the_two_binder_rows_without_the_added_line_stay_clean). Before/after shown: all 6 subtests fail with j6's lint, pass with mine.
- Snapshot: refs/tmp/e1e2e-tm-h7 (base j6, scripts tests); lane il HEAD = that.
- IN PROGRESS: proof step 3/4 in lane il (build/e1e2e-h6/h6-j5.sh over build/e1e2e-j5/regen, 7577 files; out in build/e1e2e-h6/out/{old,new}.*), full test_lint_viper.
- NEXT: read results, write report 13 (build/m4.5e1e2e/test-mutator-report-13.md), handback.
