// expect: rejected cerastes-config_macro_read @ L8
// mode: c23, c++20
// twin: tests/scalar/config_own_macro_ifdef.c
// Pins: E3: an `#undef` of the name, then a read split across a line splice (the exempt operand must not hide the split read)
// Pre-registered from record 0011 item 4, sub-item "No configuration macro read in a verified file" (questions 667 and 672), before any run on the build (it is not frozen yet): the direct read, at the line where the split name starts. The test-mutator confirms or corrects the line on the c1 build (question 160).
#include <cerastes.h>
#undef __OPTIMIZE__
#ifdef __OPTIM\
IZE__
#define FAST 1
#else
#define FAST 0
#endif

int f(void)
    CERASTES_ENSURES(r, r == 0)
{
  return FAST;
}
