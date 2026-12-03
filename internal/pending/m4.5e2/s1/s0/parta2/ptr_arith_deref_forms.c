// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0065 item 3: *(p + i) as a read and a write and *(e - 1) with e == p + n are p[i] and p[n - 1]: the place rows of record 0059 item 4, framed by the range
// Pre-registered from record 0065 item 3, before any run: verifies
#include <cerastes.h>

int read_add(int *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 2 <= n)
    CERASTES_ENSURES(r, cerastes_owns_range(p, n) && r == p[1])
{
  (void)n;
  return *(p + 1);
}

void write_add(int *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 2 <= n)
    CERASTES_ENSURES(cerastes_owns_range(p, n) && p[1] == 7)
{
  (void)n;
  *(p + 1) = 7;
}

int read_sub(int *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 0 < n)
    CERASTES_ENSURES(r, cerastes_owns_range(p, n) && r == p[n - 1])
{
  int *e = p + n;
  return *(e - 1);
}
