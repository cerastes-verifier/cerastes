#include <cerastes.h>

CERASTES_PURE bool h(int i, const int *p, int n);

CERASTES_PURE int g(const int *p, int n)
    CERASTES_REQUIRES(0 < n && cerastes_reads_range(p, n) && cerastes_forall(h, p, n));

CERASTES_PURE bool h(int i, const int *p, int n)
{
  return !(0 <= i && i < n) || (p[i] >= 0 && g(p, n) >= 0);
}

CERASTES_PURE int g(const int *p, int n)
    CERASTES_REQUIRES(0 < n && cerastes_reads_range(p, n) && cerastes_forall(h, p, n))
{
  return p[0];
}

int idx(const int *p)
    CERASTES_REQUIRES(cerastes_reads_range(p, 2))
    CERASTES_ENSURES(r, cerastes_reads_range(p, 2))
{
  CERASTES_CHECK(g(p, 2) >= 0);
  return p[0];
}

int main(void)
{
  int b[2] = {-5, 5};
  return idx(b) == -5 ? 0 : 1;
}
