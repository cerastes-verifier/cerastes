#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>
struct S { int a[3]; int b[3]; };
struct one { const int x; int y; };
CERASTES_PURE bool nn(int i, const int *a, int n) { return !(0 <= i && i < n) || a[i] >= 0; }
CERASTES_PURE bool ng(int i, const int *a, int n) { return !(0 <= i && i < n) || a[i] < 0; }
CERASTES_PURE int cnt(const int *a, int n) CERASTES_REQUIRES(0 <= n && cerastes_reads_range(a, n) && cerastes_forall(nn, a, n)) { return n; }
void f(struct one *q, const int *w) CERASTES_REQUIRES(cerastes_reads(*q) && cerastes_reads_range(w, 2) && w[0] == 1 && w[1] == 2) CERASTES_ENSURES(cerastes_reads(*q) && cerastes_reads_range(w, 2))
{
  struct one *c = q;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_INVARIANT(cerastes_forall(nn, w, 2) && (w[0] == 0 || cerastes_owns(*c)))
  CERASTES_DECREASES(3 - i)
  while (i < 3) { i++; }
}
int main(void) { return 0; }
