// expect: rejected cerastes-ambiguous_source_text @ L9
// mode: c++20
// twin: tests/scalar/source_digit_separator_closed_in_skipped_group.c
// Pins: (1) the C++ form: after a digit separator in a skipped group gcc and clang open a raw string literal that the front end does not
// Pre-registered from record 0074 item 18 (M4.6 session 11, question 679), "The rule for them" part (1) and A3's q07v_value.c (internal/pending/m4.6/s10/audits/probes-a3.tar.gz), before the build with the rule exists: one error at line 9.
#include <cerastes.h>

#if 0
1'0 R"(
#endif
#define SEEN 1
#if 0
//)"
#endif
#ifndef SEEN
#define SEEN 0
#endif

int f(void)
    CERASTES_ENSURES(r, r == 1)
{
  return SEEN;
}
