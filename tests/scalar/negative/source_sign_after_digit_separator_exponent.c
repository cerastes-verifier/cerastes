// expect: rejected cerastes-ambiguous_source_text @ L9
// mode: c23, c++20
// twin: tests/scalar/source_digit_separator_closed_in_skipped_group.c
// Pins: (4d) a `+` after an `e` that comes right after a digit separator: the front end goes on with the number, gcc and clang end it and read a character literal and a comment
// Pre-registered from record 0074 item 18 (M4.6 session 11, question 679), "The rule for them" part (4d) and the orchestrator's f2.c, before the build with the rule exists: one error at line 9.
#include <cerastes.h>

#if 0
1'e+'x' /* '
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
