// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: one const char array K handed twice and three times in one call as read ranges (chars: the sums cannot overflow): the lend divides by the number of overlapping sites plus one (/ 3 and / 4 of write / 2), the callee gives each share back
// Pre-registered from record 0075 item 11 (c) (S61 (b)'s ro_two_sites and ro_three_sites) (Part C2), before any run: verifies in both modes
#include <cerastes.h>
#include <stddef.h>
static const char K[4] = {1, 2, 3, 4};

int pair(const char *p, const char *q, int n)
    CERASTES_REQUIRES(cerastes_reads_range(p, n) && cerastes_reads_range(q, n) && 0 < n)
    CERASTES_ENSURES(r, cerastes_reads_range(p, n) && cerastes_reads_range(q, n) && r == p[0] + q[n - 1])
{
  return p[0] + q[n - 1];
}

int triple(const char *p, const char *q, const char *s, int n)
    CERASTES_REQUIRES(cerastes_reads_range(p, n) && cerastes_reads_range(q, n) && cerastes_reads_range(s, n) && 0 < n)
    CERASTES_ENSURES(r, cerastes_reads_range(p, n) && cerastes_reads_range(q, n) && cerastes_reads_range(s, n) && r == p[0] + q[0] + s[n - 1])
{
  return p[0] + q[0] + s[n - 1];
}

int two(void)
    CERASTES_ENSURES(r, r == 5)
{
  return pair(K, K, 4);
}

int three(void)
    CERASTES_ENSURES(r, r == 6)
{
  return triple(K, K, K, 4);
}

int main(void)
{
  int a = two();
  int b = three();
  CERASTES_CHECK(a == 5 && b == 6);
  (void)a;
  (void)b;
  return 0;
}
