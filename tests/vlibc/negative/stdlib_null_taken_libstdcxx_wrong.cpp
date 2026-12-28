// expect: error postcondition @ L19
// mode: c++20; platform: linux
// verify-options: --stdlib=libstdc++
// twin: tests/vlibc/stdlib_null_taken_libstdcxx.cpp
// Pins: 0083 item 4 (c), question 2146 (Audit P, F3): the program's build has no NULL behind <stdlib.h> after the pop, so vlibc's header must not define it again
// Pre-registered from record 0083 item 4 (c), before any run of this file: postcondition at the `return 2`
#pragma push_macro("NULL")
#include <cmath>
#pragma pop_macro("NULL")
#include <stdlib.h>
#include <cerastes.h>

int which()
    CERASTES_ENSURES(r, r == 1)
{
#ifdef NULL
  return 1;
#else
  return 2;  // <- here
#endif
}
