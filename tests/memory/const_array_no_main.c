// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: a unit with no main (a library file): program_start is emitted for K, and a function that reads K holds the group from its own requires
// Pre-registered from record 0075 items 9 and 11 (b) (Part C2), before any run: verifies in both modes
#include <cerastes.h>
#include <stddef.h>
const int K[3] = {5, 6, 7};

int reader(size_t i)
    CERASTES_REQUIRES(i < 3)
    CERASTES_ENSURES(r, 5 <= r && r <= 7)
{
  return K[i];
}

int second(void)
    CERASTES_ENSURES(r, r == 6)
{
  return K[1];
}
