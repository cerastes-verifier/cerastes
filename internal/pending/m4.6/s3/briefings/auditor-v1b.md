# Soundness re-read V1b: Audit V1's fix round (B1, S1, S4) and S2's tests, scoped, 40 minutes

You are the soundness-auditor of cerastes M4.6 session 3. You read and probe; you never edit any repository file or
the vlibc clone, and you never call the advisor. **Write your full report to `build/m4.6/s3/auditor-v1b/report.md`**
(scratch only under `build/m4.6/s3/auditor-v1b/`), and hand back only the verdict line (PASS, or BLOCKING with the
count), the blocking list and the report's path. Machine share: 2 verifier runs.

**What to read.** Audit V1's report `build/m4.6/s3/auditor-v1/report.md` (B1, S1, S2, S4; your predecessor's probes in
`build/m4.6/s3/auditor-v1/p/`). The fix diff: `git diff refs/tmp/m4.6-s3-v1 refs/tmp/m4.6-s3-v1d -- src/backend
internal scripts/testdata/library_fixture scripts/test_run_tests.py tests/vlibc` in
`/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.6` (the `src/vir`, `src/viper`, lint and `tests/memory`
differences between those two snapshots belong to the 597 lift, audited separately: ignore them). In `encode.cpp`:
`program_gives_restrict` (B1: `restrict` counts only from a declaration the program did not write) and
`library_callee_ok` (S1: in a contract, helper body or quantifier function written in a library file, every routine
named is declared in `<cerastes.h>`'s file or in a library file). The fix reports: `build/m4.6/s3/edg-backend-v1c-report-1.md`
and `build/m4.6/s3/test-mutator-5-report-1.md` (S2's tests; its decision 1: g02 still ends in an internal error, being
reordered in V2's build). The audit worktree `build/m4.6/s3/audit-v1` at `refs/tmp/m4.6-s3-v1d` with the exact build
`frozen/v1d` in its `build/` (reads the clone at `3e4d20f` as vlibc), and the builder's proofs
`build/m4.6/s3/edg-backend-v1d-report-1.md`.

**What to decide.**
1. B1 kept: every program-written `restrict` on a vlibc-trusted routine refused (a13, a14, a15, a20, a21, c15, the
   declaration before and after the include, C and C++), the platform's own `restrict` still accepted, and item 13's
   refusal (a `restrict` parameter with no guard-free, offset-free atom) now reproduced by the library fixture tests
   (run `LibraryFixtureTests` and read their fixtures: no atom, guarded, offset, `ensures` only, accepted, `restrict`
   only from an earlier bodiless declaration). Can a program still make the encoder count a `restrict` it wrote (a
   macro, a `#line`, a typedef'd parameter type, an attribute, a declaration in a header of its own)?
2. S1 kept by identity: g02, g06, g08, g13 refused (g02 noted); can a program still make a library contract name a
   routine of its own (a using-declaration, a namespace, an inline namespace, ADL, a template, a macro of its own)?
3. The S4 corrections true to the tool's output; the new tests (S2) as their headers say.
Each blocking item: a program that verifies though wrong, or a rule the record states that the code does not keep.
