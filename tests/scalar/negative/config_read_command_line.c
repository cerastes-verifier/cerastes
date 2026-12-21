// expect: rejected cerastes-config_macro_read @ none
// expect: rejected cerastes-config_macro_read @ L9
// mode: c23, c++20
// verify-options: -DX=__EDG_VERSION__
// twin: tests/scalar/config_own_macro_ifdef.c
// Pins: design 3.2 test 9: a macro of the command line whose replacement list holds a listed name (`-DX=__EDG_VERSION__`, through `verify-options:`) is refused with no position, used or not (`rejected ... @ none`), and the `#if X` that uses it is refused at its line (the expansion record): two errors. No native-ok: the native compile gets no -D
// Pre-registered from record 0011 item 4, sub-item "No configuration macro read in a verified file" (questions 667 and 672), before any run on the build (it is not frozen yet): two errors, one with no position (the command line) and one at the `#if` line. The test-mutator confirms or corrects the lines on the next frozen build (question 160).
#include <cerastes.h>
#if X > 0
#define SEEN 1
#else
#define SEEN 0
#endif

int f(void)
    CERASTES_ENSURES(r, r == 1)
{
  return SEEN;
}
