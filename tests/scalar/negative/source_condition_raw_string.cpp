// expect: rejected cerastes-ambiguous_source_text @ L10
// mode: c++20
// twin: tests/scalar/source_strings_outside_conditions.c
// Pins: (j) a raw string literal on a `#if` line: read as two quoted strings it hides the call around the `defined` from part (h); gcc and clang ask for `BAR` (V is 2), the front end for `FOO` (V is 1), and `r == 1` was proved
// Pre-registered from record 0011 item 4, sub-item "No text that the front end's preprocessor evaluates otherwise than the compilers" (M4.6 session 11, question 683) part (j) and Audit D (session 11, B1, d1_defined_behind_raw_string.cpp), before any run of this file on a build with the rule: one error, at the `#if` line.
#include <cerastes.h>
#define FOO BAR
#define E(x) x
#define SECOND(a, b) b
#if SECOND(R"(")", E(defined FOO))
#define V 1
#else
#define V 2
#endif
int f()
    CERASTES_ENSURES(r, r == 1)
{
  return V;
}
