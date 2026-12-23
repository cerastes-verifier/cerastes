// expect: rejected cerastes-config_macro_read @ L7
// mode: c23, c++20
// twin: tests/scalar/config_own_macro_ifdef.c
// Pins: E2: the name `__OPTIMIZE__` split by a backslash and a newline after `#ifdef` is the name (the text is read as the preprocessor reads it); refused at the line where the name starts
// Pre-registered from record 0011 item 4, sub-item "No configuration macro read in a verified file" (questions 667 and 672), before any run on the build (it is not frozen yet): the direct read, at the line where the name starts (the `#ifdef` line); UNSURE whether the build reports the first or the second physical line. The test-mutator confirms or corrects the line on the c1 build (question 160).
#include <cerastes.h>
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
