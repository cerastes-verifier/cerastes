// expect: rejected cerastes-config_macro_read @ L8
// mode: c23, c++20; platform: linux
// twin: tests/scalar/config_own_macro_ifdef.c
// Pins: E1a, route (a) alone: `#ifdef` of a tainted name makes no invocation record, so only the reached-name route sees it (glibc's `__GNUC_PREREQ` names `__GNUC__`)
// Pre-registered from record 0011 item 4, sub-item "No configuration macro read in a verified file" (questions 667 and 672), before any run on the build (it is not frozen yet): the reached name, at the `#ifdef` line. The test-mutator confirms or corrects the line on the c1 build (question 160).
#include <cerastes.h>
#include <stdlib.h>
#ifdef __GNUC_PREREQ
#define HAVE_PREREQ 1
#else
#define HAVE_PREREQ 0
#endif

int f(void)
    CERASTES_ENSURES(r, r == 1)
{
  return HAVE_PREREQ;
}
