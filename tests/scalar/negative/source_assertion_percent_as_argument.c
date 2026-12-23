// expect: rejected cerastes-ambiguous_source_text @ L10
// mode: c23, c++20
// twin: tests/scalar/source_percent_operator.c
// Pins: (6) a `%` before a `,`: an argument that a paste can join to a `:`, refused in a skipped group too (the scan does not know which lines are live)
// Pre-registered from record 0074 item 18 (M4.6 session 11, question 679), "The rule for them" part (6), before any run of this file with the rule: one error at line 10.
#include <cerastes.h>

#define CAT(a, b) a##b
#if 0
CAT(%, :)
#endif
#define SEEN 1

int f(void)
    CERASTES_ENSURES(r, r == 1)
{
  return SEEN;
}
