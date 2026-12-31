#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>
struct S { int a[3]; int b[3]; };
struct one { const int x; int y; };
CERASTES_PURE bool nn(int i, const int *a, int n) { return !(0 <= i && i < n) || a[i] >= 0; }
CERASTES_PURE bool ng(int i, const int *a, int n) { return !(0 <= i && i < n) || a[i] < 0; }
CERASTES_PURE int cnt(const int *a, int n) CERASTES_REQUIRES(0 <= n && cerastes_reads_range(a, n) && cerastes_forall(nn, a, n)) { return n; }
int g(const int *x, const int *y, const int *w)
    CERASTES_REQUIRES(cerastes_live(*x) && cerastes_live(*y) && cerastes_reads_range(w, 2) && w[0] >= 0 && w[1] >= 0)
    CERASTES_REQUIRES(cerastes_forall(nn, w, x < y ? 2 : 0) || !(x < y))
    CERASTES_ENSURES(r, cerastes_live(*x) && cerastes_live(*y) && cerastes_reads_range(w, 2))
    CERASTES_ENSURES(r, r == ((x < y) ? 1 : 0))
{
  return x < y;
}
int main(void)
{
  struct S s = {{1, 2, 3}, {4, 5, 6}};
  int w[2] = {1, 2};
  int t = g(s.a, s.b, w);
  CERASTES_CHECK(t == 1 || t == 0);
  return w[0] * 0;
}
