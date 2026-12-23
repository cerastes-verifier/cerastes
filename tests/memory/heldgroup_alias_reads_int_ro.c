// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: question 671, C2: the same with a `static const int` array, `k` a local rooted in it by the array's decay: the lend in the branch `p == k` keeps the older text
// Pre-registered from record 0075 item 9 (Amended in S16) and table T-C1/T-C2 of S16, before any run of lane C's binary: verifies in both modes
#include <cerastes.h>
#include <stddef.h>

static const int K[2] = {1, 2};

int get(const int *p)
    CERASTES_REQUIRES(cerastes_reads(*p))
    CERASTES_ENSURES(r, cerastes_reads(*p) && r == *p)
{
  return *p;
}

int f(const int *p)
    CERASTES_REQUIRES(cerastes_reads(*p))
    CERASTES_ENSURES(r, cerastes_reads(*p))
{
  const int *k = K;
  int v = 0;
  if (p == k) {
    v = get(p);
    CERASTES_CHECK(v == 1);
  }
  return v;
}

int main(void)
{
  return 0;
}
