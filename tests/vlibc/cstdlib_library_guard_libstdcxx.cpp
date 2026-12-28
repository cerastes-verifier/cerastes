// expect: verified
// expect: native-ok
// mode: c++20; platform: linux
// verify-options: --stdlib=libstdc++
// Pins: 0083 item 4 (a), question 2139: a program that defines the library's own guard of <cstdlib> gets what its build gets, nothing: no EXIT_FAILURE
// Pre-registered from record 0083 item 4 (a), before any run of this file: verifies
#define _GLIBCXX_CSTDLIB
#include <cstdlib>
#include <cerastes.h>

int which()
    CERASTES_ENSURES(r, r == 2)
{
#ifdef EXIT_FAILURE
  return 1;
#else
  return 2;
#endif
}
