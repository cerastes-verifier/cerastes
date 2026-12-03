// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0065 item 2: p - i is the exact subtraction of the offset: e - 1 read back, e - i with i <= 2 from a + 2, and (p + k) - k on a parameter
// Pre-registered from record 0065 item 2, before any run: verifies
#include <cerastes.h>

int back(void)
    CERASTES_ENSURES(r, r == 3)
{
  int a[3] = {1, 2, 3};
  int *e = a + 3;
  return *(e - 1);
}

int symbolic(int i)
    CERASTES_REQUIRES(0 <= i && i <= 2)
    CERASTES_ENSURES(r, r == 1)
{
  int a[3] = {1, 2, 3};
  int *e = a + 2;
  [[maybe_unused]] int *q = e - i;
  return a[0];
}

int round_trip(int *p, int n, int k)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 0 < n && 0 <= k && k < n)
    CERASTES_ENSURES(r, cerastes_owns_range(p, n) && r == p[0])
{
  (void)n;
  int *q = p + k;
  int *s = q - k;
  return *s;
}
