// expect: rejected cerastes-ambiguous_source_text @ L10
// mode: c23, c++20
// twin: tests/scalar/source_predicate_names_outside_conditions.c
// Pins: (f) a predicate name on a `#if` line, reached through a macro: the error is at the `#if` line, not at the `#define`. No assertion is formed here (fail closed)
// Pre-registered from record 0074 item 18 (M4.6 session 11, question 679), "The rule for them" part (6), the predicate names, before any run of this file with the rule: one error at line 10.
#include <cerastes.h>

#define HOST machine

#if !HOST
#define SEEN 1
#endif

int f(void)
    CERASTES_ENSURES(r, r == 1)
{
  return SEEN;
}
