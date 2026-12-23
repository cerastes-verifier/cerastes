# auditor-r (M4.7 session 1): a 20-minute scoped read of Commit R (string-only) before it is cut

Read `$S/briefings/common.md` for the paths and the machine rules. You run no verifier. You cannot write files under the
tree: write your report to a scratch file under `$S/auditor-r/` through the shell if you can, else hand it back in full.

**What Commit R claims.** The row M4.7 (function pointers) does not build some forms whose messages and comments named
"M4.7" as their home; those now name M8. Seven message strings in `src/backend/encode.cpp` and one comment line in each
of 17 tests under `tests/memory/negative/`. No code, no `expect:` line, no other text. The rule and the lists: the
plan's §1 "Flips", F1 and `$S/test-mutator-report-1.md` "F1"; the forms that a later part of this row does build keep
"M4.7" (`encode.cpp` "the address of a function (M4.7)" and "function pointers come with M4.7", and
`reject_struct_function_pointer_member.c`).

**Read** `git -C $W diff -- src tests` and check: (1) the diff is only what it claims, character by character (no
changed tag, position, condition; no header key line of a test other than its `// Pins:` or comment line; no `expect:`);
(2) each reworded message names the right home for the form it refuses: M8 in the plan's §1 "Not built", and no message
now sends a user to M8 for a form Parts A to N2 will build; (3) no other place in `src/`, `tests/`, `doc/`, `include/`
still names M4.7 for a form this row does not build; (4) the proof, if its files are there
(`$S/edg-backend-r-report-1.md`), shows what it says.
Verdict: PASS, or the blocking list. 20 minutes.
