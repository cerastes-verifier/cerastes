// expect: rejected cerastes-preprocessor_scan_incomplete @ L1
// expect: native-ok
// mode: c23, c++20
// twin: tests/scalar/config_own_macro_ifdef.c
// Pins: Audit A2's e03, where the compilers disagree: `0$'x'` is the pp-number `0$` and a character literal for gcc (clang does not take `0$` for a number), so the live `__OPTIMIZE__` after `'"'` is read differently: gcc-16 takes `SEEN` as 0 at both levels, clang-21 -O2 as 1; c5 verified it as 0. The strict reading: refused, whatever the build
// Pre-registered from record 0011 item 4, sub-item "No configuration macro read in a verified file" and Audit A2 (build/m4.6/s10/auditor-report-a2-1.md, its probe j1/e03_dollar_number.c), before any run on c6 (it is not frozen yet): UNSURE of the tag: c6 either reads both ways (then the direct read of `__OPTIMIZE__`, `config_macro_read` at the `#if` line, my reading) or refuses the shape it cannot fix (then `preprocessor_scan_incomplete`, same line). The first run on c6 decides and this line is corrected with the reason in this header (question 160). The test-mutator confirms or corrects the line on c6 (question 160). CORRECTED after its first run on c6 (question 160): c6 refuses the shape it cannot fix with `preprocessor_scan_incomplete`, positioned at L1 (the file), its message naming line 9 ("a quote after the number at line 9, which holds `$`, a byte from 0x80 or a universal character name, is read differently by gcc and clang"); the implementer had said so; the UNSURE above is settled as the second alternative.
#include <cerastes.h>
#define DROP(x)
#if DROP(0$'x' '"') __OPTIMIZE__ DROP('"' '9'9) + 0
#define SEEN 1
#else
#define SEEN 0
#endif
int f(void)
    CERASTES_ENSURES(r, r == 0)
{
  return SEEN;
}
