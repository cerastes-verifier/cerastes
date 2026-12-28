// expect: verified
// expect: native-ok
// mode: c++20; platform: linux
// verify-options: --stdlib=libstdc++
// Pins: record 0083 items 2 and 9: a test tied to libstdc++ is read with libstdc++. Its `std::char_traits<char>::off_type` is `long` (libc++'s is `long long`), so the call picks `kind_of(long)`: with the option dropped, `f` returns 2 and fails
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
    CERASTES_ENSURES(r, r == 1)
{
  std::char_traits<char>::off_type off = 0;
  return kind_of(off);
}
