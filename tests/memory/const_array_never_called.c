// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: a function that names K and that nobody calls still holds K: its body verifies against the group in its own requires (dead code included)
// Pre-registered from record 0075 items 9 and 11 (b) (Part C2), before any run: verifies in both modes
#include <cerastes.h>
#include <stddef.h>
static const int K[3] = {5, 6, 7};

int unused_reader(size_t i)
    CERASTES_REQUIRES(i < 3)
    CERASTES_ENSURES(r, 5 <= r && r <= 7)
{
  return K[i];
}

int main(void)
{
  return 0;
}
