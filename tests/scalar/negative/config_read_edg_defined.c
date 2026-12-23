// expect: rejected cerastes-config_macro_read @ L7
// mode: c23, c++20
// twin: tests/scalar/config_own_macro_ifdef.c
// Pins: design 3.2 test 3: `defined(__EDG__)` (group A, the clearest case: a branch no native build compiles); `defined` makes no invocation record, so only the text scan sees it (route: direct read)
// Pre-registered from record 0011 item 4, sub-item "No configuration macro read in a verified file" (questions 667 and 672), before any run on the build (it is not frozen yet): the direct read, at the `#if` line. The test-mutator confirms or corrects the line on the c1 build (question 160).
#include <cerastes.h>
#if defined(__EDG__)
#define SEEN 1
#else
#define SEEN 0
#endif

int f(void)
    CERASTES_ENSURES(r, r == 0)
{
  return SEEN;
}
