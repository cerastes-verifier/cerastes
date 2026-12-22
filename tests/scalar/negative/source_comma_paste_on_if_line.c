// expect: rejected cerastes-ambiguous_source_text @ L11
// mode: c23, c++20
// twin: tests/scalar/source_comma_paste_uses.c
// Pins: (a) a use on a `#if` line: `F(0, ) == 1` is true for the front end (SEEN is 1) and false for gcc and clang (SEEN is 0). Part (f) names this line too (the comma form holds `##`)
// Pre-registered from record 0011 item 4, sub-item "No text that the front end's preprocessor evaluates otherwise than the compilers" (M4.6 session 11, question 683) part (a), before any run of this file with the rule: one error at line 11.
#include <cerastes.h>

#define SECOND(a, b, c, ...) c
#define G(...) SECOND(__VA_ARGS__, 2, 1, 0)
#define F(a, ...) G(a, ## __VA_ARGS__)
#if F(0, ) == 1
#define SEEN 1
#endif
#ifndef SEEN
#define SEEN 0
#endif

int f(void)
    CERASTES_ENSURES(r, r == 1)
{
  return SEEN;
}
