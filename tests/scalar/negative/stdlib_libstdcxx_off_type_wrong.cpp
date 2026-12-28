// expect: error postcondition @ L25
// twin: tests/scalar/stdlib_libstdcxx_off_type.cpp
// mode: c++20; platform: linux
// verify-options: --stdlib=libstdc++
// Pins: record 0083 items 2 and 9: the twin claims what the overload for libc++'s `off_type` (`long long`) returns; over libstdc++ the call picks `kind_of(long)`, and the postcondition fails at the return
#include <string_view>
#include <cerastes.h>

int kind_of(long)
    CERASTES_ENSURES(r, r == 1)
{
  return 1;
}

int kind_of(long long)
    CERASTES_ENSURES(r, r == 2)
{
  return 2;
}

int f()
    CERASTES_ENSURES(r, r == 2)
{
  std::char_traits<char>::off_type off = 0;
  return kind_of(off);
}
