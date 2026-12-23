// expect: rejected cerastes-ambiguous_source_text @ L11
// mode: c23
// c-only: <iso646.h> spells `not` and `and` as macros in C only; in C++ they are operators (source_defined_alternative_tokens.cpp)
// twin: tests/scalar/source_defined_iso646.c
// Pins: (h) a listed limit, refused beyond the need: in C the words of <iso646.h> are names, so `not (defined A)` reads as a call around the `defined` (all three take the branch)
// Pre-registered from record 0011 item 4, sub-item "No text that the front end's preprocessor evaluates otherwise than the compilers" (M4.6 session 11, question 683) part (h), "Refused beyond the need", and Audit D (session 11, item 3), before any run of this file on a build with the rule: one error, at the `#if` line.
#include <iso646.h>
#include <cerastes.h>

#define A 1
#if not (defined NOPE) and (defined A)
#define V 1
#else
#define V 2
#endif

int f(void)
    CERASTES_ENSURES(r, r == 1)
{
  return V;
}
