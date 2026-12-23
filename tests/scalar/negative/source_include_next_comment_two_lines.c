// expect: rejected cerastes-ambiguous_source_text @ L9
// mode: c23, c++20
// twin: tests/scalar/source_include_comment_closed.c
// Pins: (2) the floor on `#include_next`, in a skipped group
// Pre-registered from record 0074 item 18 (M4.6 session 11, question 679), "The rule for them" part (2) and the record's part (2), before the build with the rule exists: one error at line 9.
#include <cerastes.h>

#if 0
#include_next <stddef.h> /* two
lines */
#endif
#define SEEN 1

int f(void)
    CERASTES_ENSURES(r, r == 1)
{
  return SEEN;
}
