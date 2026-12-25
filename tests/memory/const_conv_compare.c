// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0078 item 3: `==`, `!=`, an ordering and a difference of two pointers whose pointees differ by `const`, in `requires` and `ensures`, with the facts a contract needs beside them stated
// Pre-registered from record 0078 item 3 (Part C), before any run: verified in both modes
#include <cerastes.h>
#include <stddef.h>

int *same(const int *p)
    CERASTES_REQUIRES(cerastes_live(p))
    CERASTES_ENSURES(r, cerastes_live(p) && r == p && r == (int *)p)
{
  return (int *)p;
}

int *next(const int *p)
    CERASTES_REQUIRES(cerastes_reads_range(p, 2))
    CERASTES_ENSURES(r, cerastes_reads_range(p, 2) && p < r && r - p == 1 && r != p)
{
  return (int *)(p + 1);
}

int distinct(const int *p, int *q)
    CERASTES_REQUIRES(cerastes_reads(*p) && cerastes_owns(*q) && p != q)
    CERASTES_ENSURES(r, cerastes_reads(*p) && cerastes_owns(*q) && r == *p && *q == 0)
{
  *q = 0;
  return *p;
}

void use(void)
{
  int x = 1;
  int y = 2;
  int *s = same(&x);
  CERASTES_CHECK(s == &x);
  *s = 5;
  int a[2] = {3, 4};
  int *t = next(a);
  *t = 7;
  int d = distinct(&y, &x);
  CERASTES_CHECK(d == 2 && x == 0 && a[1] == 7);
  (void)d;
}
