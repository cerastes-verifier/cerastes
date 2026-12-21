// expect: rejected cerastes-config_macro_read @ L10
// mode: c23, c++20
// A program that tests a macro that cerastes defines differently from the build (here `__OPTIMIZE__`, which an optimizing compiler defines and cerastes never does) would be verified in a branch that the build may not compile, so the test itself is rejected, at the `#ifdef`.
// Derived from tests/scalar/negative/config_read_optimize_ifdef.c.
// Pre-registered from record 0011 item 4's sub-item "No configuration macro read in a verified file" (questions 667 and 672), before any run on the build (it is not frozen yet); the test-mutator confirms the line on it (question 160).
// tag::source[]
#include <cerastes.h>

// An optimized build compiles the first branch, an unoptimized one the second.
#ifdef __OPTIMIZE__
#define FAST 1
#else
#define FAST 0
#endif

int speed(void)
    CERASTES_ENSURES(r, r == FAST)
{
  return FAST;
}
// end::source[]
