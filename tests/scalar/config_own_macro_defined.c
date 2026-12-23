// expect: verified
// expect: native-ok
// mode: c23, c++20
// verify-options: -DMY_FAST_PATH=1
// twin-exempt: the must-fail counterparts are the rejected config_read_* tests (a rejected twin does not count for the twin rule)
// Pins: the way out, with the macro given on the verifier's command line (`-DMY_FAST_PATH=1`, through `verify-options:`; the native-ok compile gets no `-D`, so the test defaults the macro with `#ifndef`)
// Pre-registered from record 0011 item 4, sub-item "No configuration macro read in a verified file" (questions 667 and 672), before any run on the build: verifies in both modes: the option makes the `#if` branch the verified one.
#include <cerastes.h>
#ifndef MY_FAST_PATH
#define MY_FAST_PATH 0
#endif
#if MY_FAST_PATH
#define FAST 1
#else
#define FAST 0
#endif

int f(void)
    CERASTES_ENSURES(r, r == 1)
{
  return FAST;
}
