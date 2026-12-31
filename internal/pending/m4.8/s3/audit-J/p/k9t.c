#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>
struct PP { int *p; int k; };
struct S { int a[3]; int b[3]; };
CERASTES_PURE bool nn(int i, const int *a, int n) { return !(0 <= i && i < n) || a[i] >= 0; }
CERASTES_PURE int zero(const int *p) { return 0; }
CERASTES_PURE int isnull(const int *p) { return p == NULL ? 1 : 0; }
CERASTES_PURE int len(const int *a, int n) CERASTES_REQUIRES(0 <= n && cerastes_reads_range(a, n)) { return n; }
int main(void)
{
  int w[3] = {1, 2, 3};
  int c = 0;
  struct PP s = {NULL, 0};
  int *p = (int *)malloc(sizeof(int));
  if (p == NULL) { return 0; }
  int *q = p;
  free(p);
  s.p = p;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3 && c == 0)
  CERASTES_INVARIANT(c > 0 ? c == 7 : cerastes_forall(nn, w, p == q ? 1 : 2))
  CERASTES_DECREASES(3 - i)
  while (i < 3) { i++; }
  return w[0] * 0 + s.k * 0 + (q == NULL) * 0;
}
