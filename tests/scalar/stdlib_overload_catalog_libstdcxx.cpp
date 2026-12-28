// expect: verified
// expect: native-ok
// mode: c++20; platform: linux
// verify-options: --stdlib=libstdc++
// Pins: record 0083 items 5 and 9: `std::messages_base::catalog` is a type of libstdc++'s, and the overload that a call with it picks is libstdc++'s (`kind_of` returns 1 there, 2 under libc++). The twin is negative/stdlib_overload_catalog_libstdcxx_wrong.cpp.
// `std::ios_base::openmode`, the third type of the list, is libstdc++'s system enumeration `std::_Ios_Openmode` there: its refusal is negative/stdlib_overload_openmode_libstdcxx.cpp.  The argument is a declared variable: a `T{}` of such a type is refused (half B's rule).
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
    CERASTES_ENSURES(r, r == 1)
{
  std::messages_base::catalog c = 0; return kind_of(c);
}
