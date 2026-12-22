// expect: rejected cerastes-ambiguous_source_text @ L9
// mode: c23, c++20
// twin: tests/annotations/source_names_outside_ascii.c
// Pins: (4a) U+0301, a character that may continue a name and may not start one, first: the name's first character must be one that all three compilers take as a first
// Pre-registered from record 0074 item 18 (M4.6 session 11, question 679), "The rule for them" part (4a) and the record's part (4)(a), before the build with the rule exists: one error at line 9.
#include <cerastes.h>

#if 0
́1'0 /* '
#endif
#define SEEN 1
#if 0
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
