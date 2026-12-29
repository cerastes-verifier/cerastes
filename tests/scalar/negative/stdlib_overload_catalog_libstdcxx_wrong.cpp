// expect: error postcondition @ L32
// mode: c++20; platform: linux
// twin: tests/scalar/stdlib_overload_catalog_libstdcxx.cpp
// verify-options: --stdlib=libstdc++
// Pins: record 0083 items 5 and 9: the claim of libc++'s overload (2) is false with libstdc++, so the call really picked libstdc++'s.
// Pre-registered from record 0083 item 9 and record 0011 item 4, for the counterpart programs that the il-analyst measured on the base driver (S/il-analyst/counterparts.md), before any run of this file.
#include <ios>
#include <locale>
#include <cerastes.h>

int kind_of(int)
    CERASTES_ENSURES(r, r == 1)
{
  return 1;
}

int kind_of(long)
    CERASTES_ENSURES(r, r == 2)
{
  return 2;
}

int kind_of(long long)
    CERASTES_ENSURES(r, r == 3)
{
  return 3;
}

int which()
    CERASTES_ENSURES(r, r == 2)
{
  std::messages_base::catalog c = 0; return kind_of(c);  // <- here
}
