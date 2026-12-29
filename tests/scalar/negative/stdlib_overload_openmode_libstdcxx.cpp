// expect: rejected cerastes-unsupported_type @ L25
// expect: rejected cerastes-unsupported_type @ L26
// mode: c++20; platform: linux
// twin: tests/scalar/stdlib_overload_streamoff_libstdcxx.cpp
// verify-options: --stdlib=libstdc++
// Pins: record 0083 item 9: `std::ios_base::openmode` is libstdc++'s system enumeration `std::_Ios_Openmode`, which `cerastes verify` refuses; libc++'s is `unsigned`.
// Pre-registered from question 2041 (the owner's "A": this row's switch closes it) and the measured outcome of the session's driver, before the harness ran the file.
#include <cerastes.h>
#include <ios>

int kind_of(int)
    CERASTES_ENSURES(r, r == 1)
{
  return 1;
}
int kind_of(unsigned)
    CERASTES_ENSURES(r, r == 2)
{
  return 2;
}

int which()
    CERASTES_ENSURES(r, r == 2)
{
  std::ios_base::openmode o = std::ios_base::in;  // <- here
  return kind_of(o);  // <- here
}
