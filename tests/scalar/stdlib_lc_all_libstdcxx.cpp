// expect: verified
// expect: native-ok
// mode: c++20; platform: linux
// verify-options: --stdlib=libstdc++
// Pins: question 2032, record 0083 item 7: behind `<string>`, `LC_ALL` is a macro of libstdc++'s headers and of no header of libc++'s, so `#ifdef LC_ALL` takes the first arm in a build with libstdc++. cerastes reads that library by default, so the function verifies with 1. The twins are negative/stdlib_lc_all_libstdcxx_wrong.cpp and the libc++ pair stdlib_lc_all_libcxx.cpp.
// `sizeof(XS(LC_ALL))`, the other form of question 2032, is refused by other rules under both libraries (a string literal's length from a macro of a system header), so it has no test.
// Pre-registered from record 0083 item 9 and record 0011 item 4, for the counterpart programs that the il-analyst measured on the base driver (S/il-analyst/counterparts.md), before any run of this file.
#include <string>
#include <cerastes.h>

int f()
    CERASTES_ENSURES(r, r == 1)
{
#ifdef LC_ALL
  return 1;
#else
  return 0;
#endif
}
