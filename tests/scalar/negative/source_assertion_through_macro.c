// expect: rejected cerastes-ambiguous_source_text @ L8
// mode: c23, c++20
// twin: tests/scalar/source_stringize_operator.c
// Pins: (6) the same through an object-like macro: no `#` stands on the `#if` line, so the macro's replacement list is refused at its `#define`
// Pre-registered from record 0074 item 18 (M4.6 session 11, question 679), "The rule for them" part (6) and the record's part (6), before the build with the rule exists: one error at line 8.
#include <cerastes.h>

#define ON #cpu(x86_64)
#if ON
#define SEEN 1
#endif
#ifndef SEEN
#define SEEN 0
#endif

int f(void)
    CERASTES_ENSURES(r, r == 0)
{
  return SEEN;
}
