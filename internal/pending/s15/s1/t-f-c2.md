# T-F for Part C, measured again on Part C's build in W (edg-backend-f, 2026-12-25T19:58:30Z)

**No difference from `t-f-c.md`**: 84 runs (every file of the table, each mode) over HEAD's (1855e26f1b) texts of the tests, exit status and every error and warning line equal to edg-backend-d's ([R]: `edg-backend-f/tfcmp.py`, outputs `edg-backend-f/tf/`, binaries copied from W/build, sha256 `edg-backend-f/build.sha256`; 26 exit 0, 39 exit 1, 19 exit 2).
The one change to the patch: the switch `kConstCastOfLiteral` and `is_peeled_literal_cast` are gone (`literal_node_of` calls `is_const_only_pointer_cast`: what `true` did); `lit_reject_cast_char.c` verifies in both modes, as in the table.
