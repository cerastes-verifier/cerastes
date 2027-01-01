# 0017 — `_Noreturn` on a function declared through a typedef is dropped without a word, and the compilers act on it

- **Kind:** unsound
- **Found:** 2027-01-01, by S10's evaluation, the reserve area R1 (F-R1-02, Claude Mythos 5.2), at cerastes `16b59a7724` (pins: EDG `9613577df0`, Silicon `6b540aa45e`, vlibc `8034236ed6`)
- **Status:** open | with S10's fixes (`internal/notes/s10-fixes.md`)
- **Records:** 0015 item 1 (lines 24 to 26) and the page `verifying.adoc` 1365 to 1369: a function that is declared never to return is checked not to
- **Upstream:** a defect of EDG by reading (the line is upstream's, of 2014; the stock `cpfe` shows it); not reproduced on unmodified upstream main, which `internal/edg_bugs/README.md` asks for first: not filed there yet

## Summary
`_Noreturn` (and `noreturn` of `<stdnoreturn.h>`) on a function whose first declaration takes its type from a typedef or from `typeof` is dropped by the front end, with no diagnostic of any kind. cerastes checks an ordinary function. gcc and
clang build a function that does not return, and run into whatever stands behind its call when it does.

## Reproducer
`internal/pending/s10/eval/R1/findings/F-R1-02.stdnoreturn.c`, the ordinary form:
```c
#include <cerastes.h>
#include <stdnoreturn.h>
#include <stdlib.h>
typedef void handler(int code);
noreturn handler fatal;
void fatal(int code)
{
    if (code > 0)
    {
        exit(code);
    }
}
int main(void)
{
    int a[1] = {0};
    int i = 0;
    fatal(0);
    return a[i];
}
```
The smallest: `findings/F-R1-02.c`.
**Actual:** `verified`, status 0, in C23 and C++20; the lint accepts the Viper.  **Expected:** `noreturn` at the function's end, as for the twin with the type written out (`F-R1-02.twin.c`).

## Confirmation
- **W1.** UBSan, "execution reached an unreachable program point", gcc 16.2 and Apple clang 21 at `-O0` and `-O2` in C, and clang++ in C++20 (g++ does not know `_Noreturn`). Wrong by C23 6.7.5, "shall not return to its caller" (from memory).
- Confirmed by a fresh auditor (Opus), run again by the orchestrator. `internal/pending/s10/eval/R1/confirm.md`. Not run on x86-64 Linux; nothing in it depends on the host, by reading.

## Analysis
`third_party/edg/src/decl_spec.c` 10859, `apply_c11_noreturn`: the flag is set only `if (rp->type->kind == tk_routine)`; a typeref is passed over in silence. The attribute path copies the type first (`attribute.c` 8270). Setting the flag on the typedef's own type instead would make 0018.
A rule "refuse every front-end warning that was not reviewed" (0001 to 0003) does not reach it: there is no warning.
**How far it reaches** (`confirm-programs/`): `static inline _Noreturn fn g;` (`a12.c`), the declaration in a header (`a13.c`), `fn g;` in the header and `_Noreturn fn g;` in the `.c` file (`a14.c`), although `verifying.adoc` 2085 promises a refusal there. Not lost: `[[noreturn]]`, the GNU attribute, and `_Noreturn` on a
later declaration that is written out.

## Suggested fix
To be written by the fix part (S10's plan, §4). The auditor's idea, read and not tried: `noreturn_writings` (`src/backend/encode.cpp` 15546) already reads where `noreturn` is written; "the flag is set if and only if a
declaration of this very function writes it, else refuse" would catch 0017 and 0018 both.

## Impact
To be written by the fix part (S10's plan, §4).
