// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: holders that call holders: the block is named at the bottom only and held up to `main`
// Pre-registered from record 0078 item 4 (Part G1), before any run
#include <cerastes.h>
#include <stddef.h>

static const int K = 4;

static int get(const int *p)
    CERASTES_REQUIRES(cerastes_reads(*p))
    CERASTES_ENSURES(r, cerastes_reads(*p) && r == *p)
{
  return *p;
}

int inner(void)
    CERASTES_ENSURES(r, r == 4)
{
  return get(&K);
}

int middle(void)
    CERASTES_ENSURES(r, r == 5)
{
  return inner() + 1;
}

int outer(void)
    CERASTES_ENSURES(r, r == 10)
{
  return middle() + middle();
}

int main(void)
{
  int v = outer();
  CERASTES_CHECK(v == 10);
  (void)v;
  return 0;
}
