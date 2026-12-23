// expect: rejected cerastes-config_macro_read @ L8
// mode: c23, c++20
// twin: tests/scalar/config_own_macro_ifdef.c
// Pins: design 3.2 test 6: a listed name formed by `##` from two pieces of the program's text (`__OPTIMIZE__` is undefined under cerastes, so no record exists: only the formed-name route sees it)
// Pre-registered from record 0011 item 4, sub-item "No configuration macro read in a verified file" (questions 667 and 672), before any run on the build (it is not frozen yet): the formed name, at the earliest place that supplies a piece (the `#if` line; the `#define` line supplies none, its pieces are parameters). UNSURE of the line if the build reports the supplier differently. The test-mutator confirms or corrects the line on the c1 build (question 160).
#include <cerastes.h>
#define CAT(a, b) a##b
#if CAT(__OPTIM, IZE__)
#define FAST 1
#else
#define FAST 0
#endif

int f(void)
    CERASTES_ENSURES(r, r == 0)
{
  return FAST;
}
