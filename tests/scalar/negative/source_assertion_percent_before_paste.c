// expect: rejected cerastes-ambiguous_source_text @ L8
// mode: c23, c++20
// twin: tests/scalar/source_percent_operator.c
// Pins: (6) a `%` before a paste operator, which forms `%:`, the `#` of a gcc assertion: refused where it is written, used or not
// Pre-registered from record 0074 item 18 (M4.6 session 11, question 679), "The rule for them" part (6), before any run of this file with the rule: one error at line 8.
#include <cerastes.h>

#define HASH % ## :
#define SEEN 1

int f(void)
    CERASTES_ENSURES(r, r == 1)
{
  return SEEN;
}
