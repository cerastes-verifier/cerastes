// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: a pointer local tied to K read at a constant and a variable index (p[1], p[i]): the group is held, the pointer is K's own cell address
// Pre-registered from record 0075 items 6 (iv) and 11 (c) (Part C2), before any run: verifies in both modes
#include <cerastes.h>
#include <stddef.h>
static const int K[4] = {3, 1, 4, 1};

int via_local(size_t i)
    CERASTES_REQUIRES(i < 4)
    CERASTES_ENSURES(r, r == K[i])
{
  const int *p = K;
  return p[i];
}

int main(void)
{
  int v = via_local(2);
  CERASTES_CHECK(v == 4);
  (void)v;
  return 0;
}
