// expect: rejected cerastes-ambiguous_source_text @ L9
// mode: c23, c++20
// twin: tests/scalar/source_include_forward_slash_skipped_group.c
// Pins: (2) the listed limit (fail closed): the floor reads the raw characters of an include line, a line comment's among them, so a backslash in a comment after the header name is refused though all three compilers read the line alike
// Pre-registered from record 0074 item 18 (M4.6 session 11, question 679), "The rule for them" part (2) and the record's part (2), before the build with the rule exists: one error at line 9.
#include <cerastes.h>

#if 0
#include "a.h" // a\b
#endif
#define SEEN 1

int f(void)
    CERASTES_ENSURES(r, r == 1)
{
  return SEEN;
}
