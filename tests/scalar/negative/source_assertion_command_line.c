// expect: rejected cerastes-ambiguous_source_text @ none
// mode: c23, c++20
// verify-options: "-DON=#cpu(x86_64)"
// twin: tests/scalar/source_stringize_operator.c
// Pins: (6) a `#` token in an object-like macro of the command line is refused, with no position
// Pre-registered from record 0074 item 18 (M4.6 session 11, question 679), "The rule for them" part (6) and the record's part (6), before the build with the rule exists: one error with no position (the macro is defined on the command line).
#include <cerastes.h>

#define SEEN 1

int f(void)
    CERASTES_ENSURES(r, r == 1)
{
  return SEEN;
}
