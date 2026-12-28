// expect: error postcondition @ L32
// mode: c++20
// twin: tests/scalar/stdlib_overload_streamoff_libcxx.cpp
// verify-options: --stdlib=libc++
// Pins: record 0083 items 5 and 9: the claim of libstdc++'s overload (2) is false with libc++, so the call really picked libc++'s.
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
  std::streamoff o = 0; return kind_of(o);  // <- here
}
