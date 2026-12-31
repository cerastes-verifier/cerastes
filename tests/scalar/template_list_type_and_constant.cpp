// expect: verified
// expect: native-ok
// mode: c++20; platform: linux
// verify-options: --stdlib=libstdc++
// Pins: record 0084 C9 (ii): `struct N` names the type though a constant has the name, and it is accepted in a list. The twin claims other values.
#include <cerastes.h>
#include <type_traits>

struct N
{
  int m;
};

constexpr bool N = true;
static_assert(N);

int of_the_type()
    CERASTES_ENSURES(r, r == 8)
{
  return (int)sizeof(std::add_pointer_t<struct N>);
}
