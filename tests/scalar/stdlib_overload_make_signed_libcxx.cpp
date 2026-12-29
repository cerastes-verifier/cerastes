// expect: verified
// expect: native-ok
// mode: c++20
// verify-options: --stdlib=libc++
// Pins: record 0083 item 9: the same program under libc++, where `std::make_signed_t<std::streamoff>` is `long long` and the fourth overload is picked. The twin is negative/stdlib_overload_make_signed_libcxx_wrong.cpp.
// Pre-registered from question 2041 (the owner's "A": this row's switch closes it) and the measured outcome of the session's driver, before the harness ran the file.
#include <cerastes.h>
#include <ios>
#include <type_traits>

int pick(int)
    CERASTES_ENSURES(r, r == 1)
{
  return 1;
}
int pick(unsigned)
    CERASTES_ENSURES(r, r == 2)
{
  return 2;
}
int pick(long)
    CERASTES_ENSURES(r, r == 3)
{
  return 3;
}
int pick(long long)
    CERASTES_ENSURES(r, r == 4)
{
  return 4;
}

int f()
    CERASTES_ENSURES(r, r == 4)
{
  std::make_signed_t<std::streamoff> x = 0;
  return pick(x);
}
