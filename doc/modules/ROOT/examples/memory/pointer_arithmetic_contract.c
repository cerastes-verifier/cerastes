// expect: verified
// expect: native-ok
// mode: c23, c++20
// tag::source[]
#include <cerastes.h>

const int *at(const int *p, int n, int i)
    CERASTES_REQUIRES(cerastes_reads_range(p, n) && 0 <= i && i < n)
    CERASTES_ENSURES(r, cerastes_reads_range(p, n) && r == p + i)
{
  (void)n;
  return p + i;
}

const int *find(const int *p, int n, int v)
    CERASTES_REQUIRES(cerastes_reads_range(p, n) && 0 <= n)
    CERASTES_ENSURES(r, cerastes_reads_range(p, n) && p <= r && r <= p + n && r - p <= n)
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n)
  CERASTES_DECREASES(n - i)
  while (i < n) {
    if (p[i] == v) {
      return p + i;
    }
    i++;
  }
  return p + n;
}

int caller(void)
    CERASTES_ENSURES(r, r == 2)
{
  int a[4] = {5, 6, 7, 8};
  const int *b = a;
  const int *e = at(b, 4, 2);
  const int *f = find(b, 4, 7);
  CERASTES_CHECK(b <= f && f <= b + 4);
  (void)f;
  return (int)(e - b);
}
// end::source[]
