// expect: rejected cerastes-ambiguous_source_text @ L11
// mode: c23, c++20
// twin: tests/scalar/source_assert_over_lines.c
// Pins: (b) every `__LINE__` written as a token is refused, also where the three count alike as here (fail closed)
// Pre-registered from record 0011 item 4, sub-item "No text that the front end's preprocessor evaluates otherwise than the compilers" (M4.6 session 11, question 683) part (b) and the record's (b), as the orchestrator reads it, before the build with the rule exists: one error at line 11.
#include <cerastes.h>

int f(void)
    CERASTES_ENSURES(r, r == 11)
{
  return __LINE__;
}
