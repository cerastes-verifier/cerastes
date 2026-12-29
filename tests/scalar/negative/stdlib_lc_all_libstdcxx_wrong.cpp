// expect: error postcondition @ L14
// mode: c++20; platform: linux
// twin: tests/scalar/stdlib_lc_all_libstdcxx.cpp
// verify-options: --stdlib=libstdc++
// Pins: question 2032: with libstdc++ `LC_ALL` is defined, so the claim of libc++'s build (0) is false.
// Pre-registered from record 0083 item 9 and record 0011 item 4, for the counterpart programs that the il-analyst measured on the base driver (S/il-analyst/counterparts.md), before any run of this file.
#include <string>
#include <cerastes.h>

int f()
    CERASTES_ENSURES(r, r == 0)
{
#ifdef LC_ALL
  return 1;  // <- here
#else
  return 0;
#endif
}
