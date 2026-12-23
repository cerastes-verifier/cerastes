// expect: rejected cerastes-config_macro_read @ L8
// mode: c23, c++20; platform: linux
// twin: tests/scalar/config_own_macro_ifdef.c
// Pins: design 3.2 test 8, route (a): glibc's `__GNUC_PREREQ` expands `__GNUC__` and `__GNUC_MINOR__` (tainted: its replacement list names listed names), so the program's read of it is refused where it is written (glibc only: `platform: linux`)
// Pre-registered from record 0011 item 4, sub-item "No configuration macro read in a verified file" (questions 667 and 672), before any run on the build (it is not frozen yet): the reached name, at the `#if` line (the root of the invocation is the program's, the listed names are in glibc's line). The test-mutator confirms or corrects the line on the c1 build (question 160).
#include <cerastes.h>
#include <stdlib.h>
#if __GNUC_PREREQ(4, 0)
#define NEW 1
#else
#define NEW 0
#endif

int f(void)
    CERASTES_ENSURES(r, r == 0)
{
  return NEW;
}
