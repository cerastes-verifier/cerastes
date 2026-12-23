// expect: rejected cerastes-config_macro_read @ L9
// mode: c23, c++20
// twin: tests/scalar/config_own_macro_ifdef.c
// Pins: design 3.2 test 11: a read of `__clang__` (group D) in an `#elif` after a skipped `#if 0` (the directive is read as text whether or not its group is taken)
// Pre-registered from record 0011 item 4, sub-item "No configuration macro read in a verified file" (questions 667 and 672), before any run on the build (it is not frozen yet): the direct read, at the `#elif` line. The test-mutator confirms or corrects the line on the c1 build (question 160).
#include <cerastes.h>
#if 0
#define PICK 0
#elif __clang__
#define PICK 1
#else
#define PICK 2
#endif

int f(void)
    CERASTES_ENSURES(r, r == 1)
{
  return PICK;
}
