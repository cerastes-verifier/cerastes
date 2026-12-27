// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: `&K` lent to `reads` parameters, twice in one call too, from a holder that is not `main` and from `main`
// Pre-registered from record 0078 item 4 (Part G1), before any run
#include <cerastes.h>
#include <stddef.h>

static const int K = 5;

static int get(const int *p)
    CERASTES_REQUIRES(cerastes_reads(*p))
    CERASTES_ENSURES(r, cerastes_reads(*p) && r == *p)
{
  return *p;
}

static int sum2(const int *p, const int *q)
    CERASTES_REQUIRES(cerastes_reads(*p) && cerastes_reads(*q) && 0 <= *p && *p <= 100 && 0 <= *q && *q <= 100)
    CERASTES_ENSURES(r, cerastes_reads(*p) && cerastes_reads(*q) && r == *p + *q)
{
  return *p + *q;
}

int holder(void)
    CERASTES_ENSURES(r, r == 15)
{
  return get(&K) + sum2(&K, &K);
}

int main(void)
{
  int a = get(&K);
  int b = holder();
  CERASTES_CHECK(a == 5 && b == 15);
  (void)(a + b);
  return 0;
}
