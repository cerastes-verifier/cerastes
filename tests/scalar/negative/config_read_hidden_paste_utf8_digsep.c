// expect: rejected cerastes-config_macro_read @ L10
// GCC refuses the shape under -Werror=expansion-to-defined, so there is no native-ok line (dropped after the first run on c6, question 160)
// mode: c23, c++20
// twin: tests/scalar/config_own_macro_ifdef.c
// Pins: Audit A2's B1, the UTF-8 form: `0'` then a letter of two UTF-8 bytes (U+00E9) and a closing quote: the reader took a byte of 0x80 or more after `'` for a digit separator (the compilers take a separator only before an ASCII letter, digit or `_`), so the paste of `defined(a ## b)` was hidden; the gate counts the raw bytes. Refused at the `#if` line (route (b))
// Pre-registered from record 0011 item 4, sub-item "No configuration macro read in a verified file" and Audit A2 (build/m4.6/s10/auditor-report-a2-1.md, its probe j1/d02_utf8_digsep.c), before any run on c6 (it is not frozen yet): route (b) at the `#if` line, as the `$` form. The test-mutator confirms or corrects the line on c6 (question 160). CORRECTED after its first run on c6 (question 160): the `native-ok` line is dropped (replaced by a plain comment so no line moves): GCC -Wall -Wextra -Werror reports "this use of 'defined' may not be portable [-Werror=expansion-to-defined]" at the `#if` line, the very shape pinned; clang accepts it. The verifier verdict (the expect line above) passed unchanged.
#include <cerastes.h>
#define DROP(x)
#define D(a, b) (DROP(0'é') defined(a ## b) DROP('9'9))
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
