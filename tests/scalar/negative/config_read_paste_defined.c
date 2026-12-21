// expect: rejected cerastes-config_macro_read @ L8
// mode: c23, c++20
// twin: tests/scalar/config_own_macro_ifdef.c
// Pins: design 3.2 test 7: `CAT(__EDG, __)` forms a defined listed name: the formed-name route and the expansion record both reach the `#if` line (one error per line: the first route reports it)
// Pre-registered from record 0011 item 4, sub-item "No configuration macro read in a verified file" (questions 667 and 672), before any run on the build (it is not frozen yet): one error at the `#if` line. The test-mutator confirms or corrects the line on the c1 build (question 160).
#include <cerastes.h>
#define CAT(a, b) a##b
#if CAT(__EDG, __) > 0
#define SEEN 1
#else
#define SEEN 0
#endif

int f(void)
    CERASTES_ENSURES(r, r == 0)
{
  return SEEN;
}
