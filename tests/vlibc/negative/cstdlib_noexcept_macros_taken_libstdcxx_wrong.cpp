// expect: error postcondition @ L26
// mode: c++20; platform: linux
// verify-options: --stdlib=libstdc++
// twin: tests/vlibc/cstdlib_noexcept_macros_taken_libstdcxx.cpp
// Pins: 0083 item 4 (e), question 2144: the declarations keep the platform's type also where the program has taken away the macros by which glibc says it (`__THROW`, `__GLIBC__`) after the platform's header was read
// Pre-registered from record 0083 item 4 (e), before any run of this file: postcondition at the `return LABS`
#include <cmath>
#undef __THROW
#undef __GLIBC__
#include <cstdlib>
#include <cerastes.h>

struct one {
  char c;
};
struct two {
  char c[2];
};
one pick(long (*)(long) noexcept);
two pick(long (*)(long));
enum { LABS = sizeof(pick(&std::labs)) };

int labs_type()
    CERASTES_ENSURES(r, r == 2)
{
  return LABS;  // <- here
}
