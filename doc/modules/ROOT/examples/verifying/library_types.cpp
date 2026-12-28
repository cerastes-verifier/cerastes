// expect: verified
// expect: native-ok
// mode: c++20; platform: linux
// verify-options: --stdlib=libstdc++
// `std::streamoff` is `long` in libstdc++, so the call picks the overload for `long` (record 0083 items 5 and 9). The contracts of the three declarations are trusted; the one function with a body is verified against them.
// tag::source[]
#include <cerastes.h>
#include <ios>

int kind_of(int) CERASTES_ENSURES(r, r == 1);
int kind_of(long) CERASTES_ENSURES(r, r == 2);
int kind_of(long long) CERASTES_ENSURES(r, r == 3);

int kind_of_offset() CERASTES_ENSURES(r, r == 2)
{
  std::streamoff offset = 0;
  return kind_of(offset);
}
// end::source[]
