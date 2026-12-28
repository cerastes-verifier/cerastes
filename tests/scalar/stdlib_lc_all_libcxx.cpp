// expect: verified
// expect: native-ok
// mode: c++20
// verify-options: --stdlib=libc++
// Pins: question 2032: behind `<string>` libc++ defines no `LC_ALL`, so a build with libc++ takes the `#else` arm. The twin is negative/stdlib_lc_all_libcxx_wrong.cpp.
// `sizeof(XS(LC_ALL))`, the other form of question 2032, is refused by other rules under both libraries (a string literal's length from a macro of a system header), so it has no test.
// Pre-registered from record 0083 item 9 and record 0011 item 4, for the counterpart programs that the il-analyst measured on the base driver (S/il-analyst/counterparts.md), before any run of this file.
#include <string>
#include <cerastes.h>

int f()
    CERASTES_ENSURES(r, r == 0)
{
#ifdef LC_ALL
  return 1;
#else
  return 0;
#endif
}
