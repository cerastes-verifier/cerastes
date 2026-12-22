// expect: rejected cerastes-ambiguous_source_text @ L10
// mode: c++20
// twin: tests/scalar/source_defined_grouped.c
// Pins: (h) the same with a name that stands for a keyword, in C++: `defined(API)` is `defined(extern)` for gcc and clang
// Pre-registered from record 0011 item 4, sub-item "No text that the front end's preprocessor evaluates otherwise than the compilers" (M4.6 session 11, question 683) part (h) and Audit C (session 11, N1), before any run of this file on a build with the rule: one error at line 10.
#include <cerastes.h>

#define API extern
#define CHECK(x) (x)
#if CHECK(defined(API))
#define V 1
#else
#define V 2
#endif
int f()
    CERASTES_ENSURES(r, r == 1)
{
  return V;
}
