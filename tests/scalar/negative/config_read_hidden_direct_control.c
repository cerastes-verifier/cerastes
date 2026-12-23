// expect: rejected cerastes-config_macro_read @ L9
// expect: native-ok
// mode: c23, c++20
// twin: tests/scalar/config_own_macro_ifdef.c
// Pins: the control of the hidden direct read (Audit A2's e00): blanks between the tokens (`0 '$' '"'`), so the reader reads `__OPTIMIZE__`: refused as a direct read at the `#if` line; refused on c5 already
// Pre-registered from record 0011 item 4, sub-item "No configuration macro read in a verified file" and Audit A2 (build/m4.6/s10/auditor-report-a2-1.md, its probe j1/e00_control.c), before any run on c6 (it is not frozen yet): the direct read, at the `#if` line. The test-mutator confirms or corrects the line on c6 (question 160).
#include <cerastes.h>
#define DROP(x)
#if DROP(0 '$' '"') __OPTIMIZE__ DROP('"' '9' 9) + 0
#define SEEN 1
#else
#define SEEN 0
#endif
int f(void)
    CERASTES_ENSURES(r, r == 0)
{
  return SEEN;
}
