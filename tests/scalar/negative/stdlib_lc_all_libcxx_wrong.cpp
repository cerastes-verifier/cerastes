// expect: error postcondition @ L16
// mode: c++20
// twin: tests/scalar/stdlib_lc_all_libcxx.cpp
// verify-options: --stdlib=libc++
// Pins: question 2032: with libc++ `LC_ALL` is not defined, so the claim of libstdc++'s build (1) is false.
// Pre-registered from record 0083 item 9 and record 0011 item 4, for the counterpart programs that the il-analyst measured on the base driver (S/il-analyst/counterparts.md), before any run of this file.
#include <string>
#include <cerastes.h>

int f()
    CERASTES_ENSURES(r, r == 1)
{
#ifdef LC_ALL
  return 1;
#else
  return 0;  // <- here
#endif
}
