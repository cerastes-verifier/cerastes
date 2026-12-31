// expect: verified
// expect: native-ok
// mode: c++20; platform: linux
// verify-options: --stdlib=libstdc++
// Pins: record 0083 item 7 with record 0084 C9: under libstdc++, `std::pair<short, int>` has the size 8, by name and through a typedef. The twin claims another size.
#include <cerastes.h>
#include <utility>

typedef std::pair<short, int> Two;

int of_a_pair()
    CERASTES_ENSURES(r, r == 8)
{
  return (int)sizeof(std::pair<short, int>);
}

int through_a_typedef()
    CERASTES_ENSURES(r, r == 8)
{
  return (int)sizeof(Two);
}
