// expect: rejected cerastes-ambiguous_source_text @ L10
// mode: c++20
// twin: tests/scalar/source_comment_before_directive.c
// Pins: (5) the same after the end of a raw string literal that began on an earlier line with a token before it
// Pre-registered from record 0074 item 18 (M4.6 session 11, question 679), "The rule for them" part (5) and the record's part (5), before the build with the rule exists: one error at line 10.
#include <cerastes.h>

#if 0
x = R"(
)" #else
#define SEEN 1
#endif
#ifndef SEEN
#define SEEN 0
#endif

int f(void)
    CERASTES_ENSURES(r, r == 1)
{
  return SEEN;
}
