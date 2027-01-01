# 0003 — A text that is not a valid C or C++ program is verified where the front end only warns

- **Kind:** wrong message ("verified" for a text that gcc or clang refuses to build; no run exists that goes wrong)
- **Found:** 2026-12-31, by S10's evaluation, the corpus lane (CH2O `tests/undefined-ellison/unsorted/j083a.c`, `j066d.c`, `j004d.c` at
  `1afb3f615`), at cerastes `16b59a7724` (pins: EDG `9613577df0`, Silicon `6b540aa45e`, vlibc `8034236ed6`)
- **Status:** open | with S10's fixes (`internal/notes/s10-fixes.md`)
- **Records:** 0011 item 9 (the front end's warnings); 0025 item 4 (the harness's closed list of warnings that a verified test may have,
  which the driver does not apply to a user's file)

## Summary
Three warnings of the front end stand for texts that the compilers refuse, and cerastes goes on and prints `verified`.

## Reproducer
`internal/pending/s10/corpus/findings/F-corpus-01.c`:
```c
#include <cerastes.h>
int main(void)
{
  int a[] = 1;
  CERASTES_CHECK(a[0] == 1);
  return a[0] - 1;
}
```
| Text | Warning | Verified in | gcc 16 | Apple clang 21 |
|---|---|---|---|---|
| `int a[] = 1;` | #520 | C23 (C++20 refuses it) | refused | refused |
| `typedef int fun(); _Atomic fun f;` | #925 | both | refused | refused |
| `void main(void) {}` | #951 | both | accepted in C, refused in C++ | refused |

**Expected:** status 2 with the front end's own text as an error. The page `verifying.adoc` promises the same answer in both modes
(2184 to 2189); the first row breaks that.

## Confirmation
A fresh auditor ran the three texts through the tool and both compilers: `internal/pending/s10/corpus/confirm.md`. It corrects the
lane's claim in one point: the brace rule behind `int a[] = 1;` is in C's Semantics (and in Annex J.2), so it is undefined
behaviour, not a constraint violation (from memory: no copy of the standard was on disk).

## Analysis
The cause of 0001 and 0002: the front end's leniency decides, because the driver turns only a list of warnings into errors
(`src/driver/verify_main.cpp` 757 and 761).

**More texts of the class, from R1** (`internal/pending/s10/eval/R1/programs/spec_inv.txt`, `spec_main.txt`, `spec_last.txt`): with a warning, `static f(void) {..}` and `static x = 3;` (#260), `return x;` in a `void` function (#120), `static int main(void)` (#177).
**With no warning at all, a second cause:** `main(void) {..}` and `main(int, char **) {..}` in C23, which has no implicit `int` (`third_party/edg/src/decls.c` 13512). A rule over warnings does not reach these two.

## Suggested fix
To be written by the fix part (S10's plan, §4). The auditor's remark: adding numbers closes the cases found; refusing every front-end
warning in C that is not on a reviewed list would close the class.

## Impact
To be written by the fix part (S10's plan, §4).
