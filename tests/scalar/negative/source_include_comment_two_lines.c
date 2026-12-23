// expect: rejected cerastes-ambiguous_source_text @ L7
// mode: c23, c++20
// twin: tests/scalar/source_include_comment_closed.c
// Pins: (2) the floor: a block comment that does not close on an include line is refused even after an ordinary header name, where the five readings agree
// Pre-registered from record 0074 item 18 (M4.6 session 11, question 679), "The rule for them" part (2) and the record's part (2), before the build with the rule exists: one error at line 7.
#include <cerastes.h>
#include <stddef.h> /* a comment after an ordinary header name
   runs over two lines */

#define SEEN 1

int f(void)
    CERASTES_ENSURES(r, r == 1)
{
  return SEEN;
}
