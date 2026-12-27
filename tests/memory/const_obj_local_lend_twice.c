// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: one frozen cell lent twice in one call, scalar, array and structure member: each lend takes a fraction of the const share and gives it back
// Pre-registered from record 0078 item 2 (Part L), before any run: verified
#include <cerastes.h>
#include <stddef.h>

struct P {
  int x;
  int y;
};

static int sum2(const int *p, const int *q)
    CERASTES_REQUIRES(cerastes_reads(*p) && cerastes_reads(*q) && 0 <= *p && *p <= 100 && 0 <= *q && *q <= 100)
    CERASTES_ENSURES(r, cerastes_reads(*p) && cerastes_reads(*q) && r == *p + *q)
{
  return *p + *q;
}

static int ends(const int *a, const int *b)
    CERASTES_REQUIRES(cerastes_reads_range(a, 2) && cerastes_reads_range(b, 2) && 0 <= a[0] && a[0] <= 100 && 0 <= b[1] && b[1] <= 100)
    CERASTES_ENSURES(r, cerastes_reads_range(a, 2) && cerastes_reads_range(b, 2) && r == a[0] + b[1])
{
  return a[0] + b[1];
}

int use(void)
    CERASTES_ENSURES(r, r == 21)
{
  const int k = 7;
  const int a[2] = {1, 2};
  const struct P p = {3, 1};
  int u = sum2(&k, &k);
  int v = ends(a, a);
  int w = sum2(&p.x, &p.x);
  return u + v + w - 2;
}
