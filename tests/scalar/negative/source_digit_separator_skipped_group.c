// expect: rejected cerastes-ambiguous_source_text @ L9
// mode: c23, c++20
// twin: tests/scalar/source_digit_separator_closed_in_skipped_group.c
// Pins: (1) a digit separator in a skipped group before a comment opener: gcc and clang read the number `1'0` and open a comment (SEEN is 0), the front end reads the start of a character literal and opens none (SEEN is 1, so `r == 1` was proved of a program that returns 0, with no macro at all)
// Pre-registered from record 0074 item 18 (M4.6 session 11, question 679), "The rule for them" part (1) and A3's q07v_value.c (internal/pending/m4.6/s10/audits/probes-a3.tar.gz), before the build with the rule exists: one error at line 9.
#include <cerastes.h>

#if 0
1'0 /*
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
