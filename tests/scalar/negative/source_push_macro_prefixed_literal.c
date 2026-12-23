// expect: rejected cerastes-ambiguous_source_text @ L11
// expect: frontend-warning wide_string_not_allowed @ L11
// expect: frontend-warning no_prior_push_macro @ L14
// mode: c23, c++20
// twin: tests/scalar/source_push_macro_plain_literal.c
// Pins: (e) a prefixed literal: the front end ignores the push with a warning (N stays 2), gcc restores 1, so `r == 2` was proved of a program that returns 1. The `no_prior_push_macro` line was added after the first run on c3b (question 160): the front end ignores the prefixed push, so its plain `pop_macro` warns too; with that added header line the other two lines moved from 10 to 11
// Pre-registered from record 0011 item 4, sub-item "No text that the front end's preprocessor evaluates otherwise than the compilers" (M4.6 session 11, question 683) part (e) and M4.6 session 11's il-analyst report 3 (E), before the build with the rule exists: one error at line 10.
#include <cerastes.h>

#define N 1
#pragma push_macro(u8"N")
#undef N
#define N 2
#pragma pop_macro("N")

int f(void)
    CERASTES_ENSURES(r, r == 2)
{
  return N;
}
