// expect: verified
// expect: native-ok
// mode: c23, c++20
// The same program testing a macro of its own, `MY_FAST_PATH`: both builds read the program's text the same way (it is undefined here and in the build, until the same `-D` is given to both), and the program verifies.
// The twin of config_macro_rejected.c (`__OPTIMIZE__` replaced by `MY_FAST_PATH`).
// tag::source[]
#include <cerastes.h>

// Your own macro: give the same -D to cerastes and to your build.
#ifdef MY_FAST_PATH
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
