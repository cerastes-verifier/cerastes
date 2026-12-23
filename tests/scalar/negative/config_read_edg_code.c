// expect: rejected cerastes-config_macro_read @ L11
// mode: c23, c++20
// twin: tests/scalar/config_names_in_comments_and_strings.c
// Pins: design 3.2 test 4: a read of `__EDG_VERSION__` (group A) in code, not in a directive (routes: direct read and the expansion record at one line: one error)
// Pre-registered from record 0011 item 4, sub-item "No configuration macro read in a verified file" (questions 667 and 672), before any run on the build (it is not frozen yet): one error at the line of the use (the first route that reaches the line, the direct read, reports it). The test-mutator confirms or corrects the line on the c1 build (question 160).
#include <cerastes.h>

int f(void)
    CERASTES_ENSURES(r, r == 1)
{
  int n = __EDG_VERSION__;
  return n > 0;
}
