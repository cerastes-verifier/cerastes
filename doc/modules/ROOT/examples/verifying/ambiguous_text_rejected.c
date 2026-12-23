// expect: rejected cerastes-ambiguous_source_text @ L9
// mode: c23, c++20
// GCC and Clang read `1'0` as a number and then the start of a comment; cerastes's front end reads the quote in a skipped group as the start of a character. SEEN is 0 for the first two and 1 for the front end, so the program is rejected at the line where the two readings part.
// Derived from tests/scalar/negative/source_digit_separator_skipped_group.c.
// tag::source[]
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
// end::source[]
