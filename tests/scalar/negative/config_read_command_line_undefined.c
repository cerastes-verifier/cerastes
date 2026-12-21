// expect: rejected cerastes-config_macro_read @ none
// expect: rejected cerastes-config_macro_read @ L9
// mode: c23, c++20
// verify-options: -DX=__OPTIMIZE__
// twin: tests/scalar/config_own_macro_ifdef.c
// Pins: E1e: as config_read_command_line.c with a listed name that cerastes leaves UNDEFINED (`-DX=__OPTIMIZE__`): the front end makes no invocation record for it inside `X`, so the command-line macro's own error (no position) and the `#if X` line (the macro `X` is the program's read of a tainted name) are the two errors
// Pre-registered from record 0011 item 4, sub-item "No configuration macro read in a verified file" (questions 667 and 672), before any run on the build (it is not frozen yet): two errors, one with no position and one at the `#if` line. The test-mutator confirms or corrects the lines on the next frozen build (question 160).
#include <cerastes.h>
#if X
#define FAST 1
#else
#define FAST 0
#endif

int f(void)
    CERASTES_ENSURES(r, r == 0)
{
  return FAST;
}
