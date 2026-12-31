#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>
struct S { int a[3]; int b[3]; };
struct one { const int x; int y; };
CERASTES_PURE bool nn(int i, const int *a, int n) { return !(0 <= i && i < n) || a[i] >= 0; }
CERASTES_PURE bool ng(int i, const int *a, int n) { return !(0 <= i && i < n) || a[i] < 0; }
CERASTES_PURE int cnt(const int *a, int n) CERASTES_REQUIRES(0 <= n && cerastes_reads_range(a, n) && cerastes_forall(nn, a, n)) { return n; }
int main(void)
{
  struct S s = {{1, 2, 3}, {4, 5, 6}};
  int w[2] = {1, 2};
  int *x = s.a;
  int *y = s.b;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_INVARIANT(i < 0 || cerastes_forall(nn, w, !(y < x) ? 2 : 0))
  CERASTES_DECREASES(3 - i)
  while (i < 3) { i++; }
  CERASTES_CHECK(i > 5 || cerastes_forall(nn, w, x < y ? 2 : 0));
  return w[0] * 0 + s.a[0] * 0 + s.b[0] * 0;
}
