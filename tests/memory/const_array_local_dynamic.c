// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: a local const array whose list is not constant (a parameter's value): an ordinary local list, the cells are stores; a read of it is a memory read, never a folded one
// Pre-registered from record 0075 item 11 (a) (Part C2), before any run: verifies in both modes
#include <cerastes.h>
#include <stddef.h>
int pair(int n)
    CERASTES_REQUIRES(0 <= n && n < 100)
    CERASTES_ENSURES(r, r == n + 3)
{
  const int a[2] = {n, 3};
  return a[0] + a[1];
}

int main(void)
{
  int v = pair(4);
  CERASTES_CHECK(v == 7);
  (void)v;
  return 0;
}
