// expect: rejected cerastes-ambiguous_source_text @ L9
// mode: c23, c++20
// twin: tests/annotations/source_names_outside_ascii.c
// Pins: (4a) U+00D7 right after a directive's name: gcc reads an `#include` line with a header name and opens a comment, the front end and clang do not
// Pre-registered from record 0074 item 18 (M4.6 session 11, question 679), "The rule for them" part (4a) and M4.6 session 11's il-analyst report 1 (H2), before the build with the rule exists: one error at line 9.
#include <cerastes.h>

#if 0
#include×<a//b> /*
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
