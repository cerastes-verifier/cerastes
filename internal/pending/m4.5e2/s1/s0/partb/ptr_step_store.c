// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0065 item 6: *p++ = v (the address is the old value: the sequencing of the integer forms) on a parameter under a range, and *q++ = *p++ over two local arrays (distinct pointer variables; one element read and one written per expression)
// Pre-registered from record 0065 item 6, before any run: verifies
#include <cerastes.h>

int fill(int *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 2 <= n)
    CERASTES_ENSURES(r, cerastes_owns_range(p, n) && p[0] == 1 && p[1] == 2 && r == 0)
{
  (void)n;
  *p++ = 1;
  *p++ = 2;
  return 0;
}

int copy(void)
    CERASTES_ENSURES(r, r == 3)
{
  int a[2] = {1, 2};
  int b[2] = {0, 0};
  int *p = a;
  int *q = b;
  *q++ = *p++;
  *q++ = *p++;
  return b[0] + b[1];
}
