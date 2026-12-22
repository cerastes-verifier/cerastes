// expect: rejected cerastes-ambiguous_source_text @ L9
// mode: c23, c++20
// twin: tests/scalar/source_include_comment_closed.c
// Pins: the listed limit of (2): the floor reads the characters of a line, so a line inside a block comment that looks like an `#include` with a backslash is refused too (fail closed: the three compilers read it alike)
// Pre-registered from record 0074 item 18 (M4.6 session 11, question 679), "The rule for them" part (2) and Audit A (session 11, S2), before any run of this file with the rule: one error at line 9.
#include <cerastes.h>

/*
#include "a\b.h"
*/
#define SEEN 1

#ifndef SEEN
#define SEEN 0
#endif

int f(void)
    CERASTES_ENSURES(r, r == 1)
{
  return SEEN;
}
