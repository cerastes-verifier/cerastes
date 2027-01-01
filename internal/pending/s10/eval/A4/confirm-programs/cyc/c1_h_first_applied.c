#include <cerastes.h>
#include <stddef.h>

CERASTES_PURE bool h(int i, const int *p, int n);

CERASTES_PURE bool allz(const int *p, int n)
    CERASTES_REQUIRES(0 <= n && cerastes_reads_range(p, n))
    CERASTES_ENSURES(r, cerastes_forall(h, p, n));

CERASTES_PURE bool h(int i, const int *p, int n)
    CERASTES_REQUIRES(0 <= n && cerastes_reads_range(p, n))
{
  return !(0 <= i && i < n) || (p[i] == 0 && allz(p, n));
}

int idx(const int *p)
    CERASTES_REQUIRES(cerastes_reads_range(p, 2) && p[0] == 5)
    CERASTES_ENSURES(r, cerastes_reads_range(p, 2) && 0 <= r && r < 2)
{
  CERASTES_CHECK(h(0, p, 2) || !h(0, p, 2));
  CERASTES_CHECK(allz(p, 2));
  return p[0];
}

CERASTES_PURE bool allz(const int *p, int n)
    CERASTES_REQUIRES(0 <= n && cerastes_reads_range(p, n))
    CERASTES_ENSURES(r, cerastes_forall(h, p, n))
{
  return true;
}

int main(void)
{
  int a[2] = {0, 0};
  int b[2] = {5, 5};
  return a[idx(b)];
}
