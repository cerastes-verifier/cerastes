# test-mutator-d report 3 (S14 session 1): the pins Audit CB found missing

Outcome: nine drafts added to $S/test-mutator/KEEPS (all pred_keeps_reject_*); the eight run match their headers in both modes, `pred_keeps_reject_strlen.c` NOT RUN (cb accepts the form; it needs edg-backend-d's build). Nothing in $W/tests. [R]

| draft | header |
|---|---|
| one_argument | cerastes-unsupported_expression @ L56 |
| not_a_loop (an `if`) | attr_requires_iteration_statement @ L51 (#3605) |
| on_declaration | wrong_entity_for_attribute @ L53 (#1835) |
| whole_in_code | cerastes-spec_call_in_code @ L59 |
| define_keeps, undef_whole | cerastes-annotation_macro_changed @ L9 |
| part_not_taken (`&b[1] == q`) | cerastes-unsupported_annotation @ L59 |
| part_not_integer (`?:` of pointers) | cerastes-unsupported_annotation @ L56 |
| strlen (the auditor's l_strlen.c) | cerastes-unsupported_annotation @ L44, not run |

- Correction to report 1: my check ignored warnings, and run_tests.py does not. The `forall` draft printed two unused-variable warnings and would have failed there. It now uses the variables in code, so its line moved from L63 to L64 (my own uncommitted draft). `part_not_taken` had the same kind of warning, in c++20 only, and was fixed before this report. keeps_check.py now fails on any warning: 40 files x 2 modes = 80 OK, 0 BAD. `--check-headers` on the set: 41 of 41.
- The set is now 41 files: 40 for the commit, without not_built.
- Not covered by any draft: the classes of Audit CB note 5 (clause dropped where no body is read), as they verify today.
- Counsel calls: none. Processes: none of mine.
