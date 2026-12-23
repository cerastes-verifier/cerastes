// expect: verified
// expect: native-ok
// mode: c++20
// Pins: the way out in C++ (a macro of the program's own): the partner of the config_read_cpp_* tests of tests/annotations/negative/
// Pre-registered from record 0011 item 4, sub-item "No configuration macro read in a verified file" (questions 667 and 672), before any run on the build: verifies: no listed name is read.
#include <cerastes.h>
#ifdef MY_CONFIG
#define CONFIG 1
#else
#define CONFIG 0
#endif

int f()
    CERASTES_ENSURES(r, r == 0)
{
  return CONFIG;
}
