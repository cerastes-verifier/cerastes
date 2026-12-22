// expect: rejected cerastes-ambiguous_source_text @ L9
// mode: c++20
// twin: tests/annotations/source_names_outside_ascii.c
// Pins: (4a) the delimited spelling `\u{...}`: one name and a string for the three compilers, a raw string literal for a reader that does not know the spelling, which then agrees with itself and is wrong (gcc and clang: SEEN is 0)
// Pre-registered from record 0074 item 18 (M4.6 session 11, question 679), "The rule for them" part (4a) and M4.6 session 11's il-analyst report 2 (H6), before the build with the rule exists: one error at line 9.
#include <cerastes.h>

#if 0
\u{e9}R"("
1'0 /* '
#endif
#define SEEN 1
#if 0
//)"
*/
#endif
#ifndef SEEN
#define SEEN 0
#endif

int f(void)
    CERASTES_ENSURES(r, r == 1)
{
  return SEEN;
}
