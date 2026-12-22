// expect: rejected cerastes-ambiguous_source_text @ L8
// mode: c23, c++20
// twin: tests/scalar/source_stringize_operator.c
// Pins: (6) a gcc assertion: `#if #cpu(x86_64)` is true for gcc (SEEN is 1) and false for the front end (SEEN is 0, so `r == 0` was proved of a program that returns 1 with gcc)
// Pre-registered from record 0074 item 18 (M4.6 session 11, question 679), "The rule for them" part (6) and the record's part (6), before the build with the rule exists: one error at line 8.
#include <cerastes.h>

#if #cpu(x86_64)
#define SEEN 1
#endif
#ifndef SEEN
#define SEEN 0
#endif

int f(void)
    CERASTES_ENSURES(r, r == 0)
{
  return SEEN;
}
