// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: question 671, condition (H), C2: under `if (p == k)`, `k` a local rooted in a read-only array, the callee reads the same read-only array, so it holds its group; the lend keeps the own amount
// Pre-registered from record 0075 item 9 (Amended in S16, Commit R-D: conditions (T) and (H)), before any run of the second build: verifies in both modes (as today)
#include <cerastes.h>
#include <stddef.h>

static const int K[2] = {1, 2};

int getk(const int *p)
    CERASTES_REQUIRES(cerastes_reads(*p))
    CERASTES_ENSURES(r, cerastes_reads(*p) && r == *p)
{
  int i = 0;
  (void)K[i];
  return *p;
}

int f(const int *p)
    CERASTES_REQUIRES(cerastes_reads(*p))
    CERASTES_ENSURES(r, cerastes_reads(*p) && r == *p)
{
  const int *k = K;
  if (p == k) {
    return getk(p);
  }
  return *p;
}

int main(void)
{
  return 0;
}
