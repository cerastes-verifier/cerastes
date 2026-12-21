// expect: verified
// expect: native-ok
// mode: c23, c++20
// twin-exempt: the must-fail counterparts are the rejected config_read_* tests (a rejected twin does not count for the twin rule)
// Pins: the way out the diagnostic names (question 667): a macro of the program's own (`MY_FAST_PATH`) is tested instead of a configuration macro; undefined here, in the verifier and in a native build alike
// Pre-registered from record 0011 item 4, sub-item "No configuration macro read in a verified file" (questions 667 and 672), before any run on the build: verifies in both modes: no listed name is read.
#include <cerastes.h>
#ifdef MY_FAST_PATH
#define FAST 1
#else
#define FAST 0
#endif

int f(void)
    CERASTES_ENSURES(r, r == 0)
{
  return FAST;
}
