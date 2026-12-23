// expect: rejected cerastes-config_macro_read @ L8
// expect: rejected cerastes-config_macro_read @ L13
// mode: c23, c++20
// twin: tests/scalar/config_own_macro_ifdef.c
// Pins: record 0011 item 4, one error per line: a macro whose replacement list holds `__EDG__` and that is USED is two errors, the definition line (the direct read) and the line of the use (the expansion record: the root `M` is the program's, its child `__EDG__` is listed)
// Pre-registered from record 0011 item 4, sub-item "No configuration macro read in a verified file" (questions 667 and 672), before any run on the build (it is not frozen yet): two errors, at the `#define` line and at the line that uses the macro. The test-mutator confirms or corrects the lines on the c1 build (question 160).
#include <cerastes.h>
#define M __EDG__

int f(void)
    CERASTES_ENSURES(r, r == 1)
{
  return M > 0;
}
