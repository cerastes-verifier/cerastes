// expect: rejected cerastes-ambiguous_source_text @ L9
// mode: c23, c++20
// twin: tests/annotations/source_names_outside_ascii.c
// Pins: (4a) U+00D7 is in no name: the compilers take it apart from the number `1'0` that follows, and open a comment where a reader that takes `×1` for a name opens none (gcc and clang: SEEN is 0; the front end: 1)
// Pre-registered from record 0074 item 18 (M4.6 session 11, question 679), "The rule for them" part (4a) and M4.6 session 11's il-analyst report 1 (H1), before the build with the rule exists: one error at line 9.
#include <cerastes.h>

#if 0
×1'0 /* '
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
