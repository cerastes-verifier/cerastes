// expect: error postcondition @ L33
// mode: c++20; platform: linux
// verify-options: --stdlib=libstdc++
// twin: tests/vlibc/cstdlib_noexcept_libstdcxx.cpp
// Pins: 0083 item 4 (e), question 2144: vlibc's declarations give std::labs and std::strlen the types that the platform gave them, noexcept included; without it the overload over the plain pointer type is chosen and sizeof is 2
// Pre-registered from record 0083 item 4 (e), before any run of this file: postcondition at the `return STRLEN`
#include <cstdlib>
#include <cstring>
#include <cerastes.h>

struct one {
  char c;
};
struct two {
  char c[2];
};
one pick_labs(long (*)(long) noexcept);
two pick_labs(long (*)(long));
enum { LABS = sizeof(pick_labs(&std::labs)) };
one pick_strlen(decltype(sizeof 0) (*)(const char *) noexcept);
two pick_strlen(decltype(sizeof 0) (*)(const char *));
enum { STRLEN = sizeof(pick_strlen(&std::strlen)) };

int labs_type()
    CERASTES_ENSURES(r, r == 1)
{
  return LABS;
}

int strlen_type()
    CERASTES_ENSURES(r, r == 2)
{
  return STRLEN;  // <- here
}
