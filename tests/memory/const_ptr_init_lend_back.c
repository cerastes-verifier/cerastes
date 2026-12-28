// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0078 item 11, "A lend through `gp`": a callee that names no block gives the share back, so a holder of K can be called after it
// Pre-registered from record 0078 item 11 and audit P's programs, before this file's first run
#include <cerastes.h>
#include <stddef.h>

static const int K[3] = {1, 2, 3};
static const int *gp = K;

static void look(const int *q)
    CERASTES_REQUIRES(cerastes_reads(*q))
    CERASTES_ENSURES(cerastes_reads(*q))
{
  (void)q;
}

static int first(void)
    CERASTES_REQUIRES(cerastes_reads(gp) && gp == K)
    CERASTES_ENSURES(r, cerastes_reads(gp) && r == 1)
{
  return gp[0];
}

int main(void)
{
  look(gp);
  int a = gp[0];
  CERASTES_CHECK(a == 1);
  int b = first();
  return a + b - 2;
}
