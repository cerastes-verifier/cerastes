# edg-fork-m-2, report 3 (2026-12-23 06:5xZ): run M (81af5f444b)

## Outcome
**Not as expected: one more difference**, `changes/GH-generic-lambda-substitution` cases 1, 2, 4, 6, 8 in
`edg_x86_64_cp`: `FAIL` (recorded) -> `PASS--OUTPUT MISMATCH`. Otherwise exactly the expected list. Nothing fixed.
Run T was started right after run M, as ordered.

## The run
06:31Z to 06:43Z, 24 jobs, `edgy` exit 0. Commit 81af5f444b [R: runs/M/commit.txt]. s16-check was idle (only
`sleep infinity`) at the start and gone at the end.

| Suite | x64 non-PASS (diff) | x64_cp non-PASS (diff) |
|---|---|---|
| changes | 89 (3) | 171 (5) |
| regressions | 10 (0) | 21 (0) |
| imported | 9057 (3) | 9042 (3) |
| edg | 84 (1) | 266 (1) |
| cwg | 150 (2) | 150 (1) |
| stdlib | 3 (0) | 3 (0) |

`cmp_run.py` = `edgy`'s own +/- lines: 9 and 10, the same tests and statuses [R: runs/M/cmp.txt, run.log].
- x64: run U's six (cwg1835, cwg2881, edg/gnats/21769, pr106188, pr115905, lambda-04-templ-parm) and
  GH-postfunc-subst-error 10, 11, 14.
- x64_cp: run U's five, and GH-generic-lambda-substitution 1, 2, 4, 6, 8.
GH tests with a runtime archive: x64 139 tests, 875 cases (872 PASS, the 3 above); x64_cp 121 tests, 806 cases
(801 PASS, the 5 above).

## The unexpected five
The `_cp` recordings (`.GH-generic-lambda-substitution.rto/edg_x86_64_cp.{1,2,4,6,8}.1.txt`) expect errors from the
second compile: the C++-generating back end wrote the generic lambda without its body (`[](auto x){ }`). On the merge
it writes the body and the generated code compiles: the observed output is empty [R: the case's change.diff; locally,
`cpfe-cp` of c7c4769bca against the merge, $S/m/asm/gl/]. Not seen locally before because report 1 and 2 compared with
`--no_code_gen` or did not compare generated code. Front end diagnostics are not involved. The commit: see below.

**Added 06:46Z: the commit** is upstream `cb9b7b6ac5` (details in report 4).
