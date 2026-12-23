// expect: rejected cerastes-config_macro_read @ L10
// GCC refuses the shape under -Werror=expansion-to-defined, so there is no native-ok line (dropped after the first run on c6, question 160)
// mode: c23, c++20
// twin: tests/scalar/config_own_macro_ifdef.c
// Pins: Audit A2's B1 (the paste gate must not rest on the reader): `0'$'` is, for gcc, clang and the front end, the number `0` and the character literal `'$'`, but the shared reader took the `'` for a digit separator before `$`, paired the quotes one off and so missed the paste in `defined(a ## b)` between them; the gate now opens on the raw bytes. `D(__OPTI, MIZE__)` forms `__OPTIMIZE__` (group B) inside `defined`: refused at the `#if` line, the earliest place that supplies a piece
// Pre-registered from record 0011 item 4, sub-item "No configuration macro read in a verified file" and Audit A2 (build/m4.6/s10/auditor-report-a2-1.md, its probe j1/d01_dollar_digsep.c), before any run on c6 (it is not frozen yet): the formed name, route (b), at the `#if` line that supplies the pieces `__OPTI` and `MIZE__` (c3 reported the same line for the blank-separated control). `defined` makes no expansion record. The test-mutator confirms or corrects the line on c6 (question 160). CORRECTED after its first run on c6 (question 160): the `native-ok` line is dropped (replaced by a plain comment so no line moves): GCC -Wall -Wextra -Werror reports "this use of 'defined' may not be portable [-Werror=expansion-to-defined]" at the `#if` line, the very shape pinned; clang accepts it. The verifier verdict (the expect line above) passed unchanged.
#include <cerastes.h>
#define DROP(x)
#define D(a, b) (DROP(0'$') defined(a ## b) DROP('9'9))
#if D(__OPTI, MIZE__)
#define SEEN 1
#else
#define SEEN 0
#endif
int f(void)
    CERASTES_ENSURES(r, r == 0)
{
  return SEEN;
}
