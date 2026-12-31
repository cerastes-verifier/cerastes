#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>
struct S { int a[3]; int b[3]; };
struct one { const int x; int y; };
CERASTES_PURE bool nn(int i, const int *a, int n) { return !(0 <= i && i < n) || a[i] >= 0; }
CERASTES_PURE bool ng(int i, const int *a, int n) { return !(0 <= i && i < n) || a[i] < 0; }
CERASTES_PURE int cnt(const int *a, int n) CERASTES_REQUIRES(0 <= n && cerastes_reads_range(a, n) && cerastes_forall(nn, a, n)) { return n; }
void f(struct S *s, struct one *q) CERASTES_REQUIRES(cerastes_owns(*s) && cerastes_reads(*q)) CERASTES_ENSURES(cerastes_owns(*s) && cerastes_reads(*q))
{
  const int *x = s->a;
  const int *y = s->b;
  struct one *c = q;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_INVARIANT(!(x < y) || cerastes_owns(*c))
  CERASTES_DECREASES(3 - i)
  while (i < 3) { i++; }
}
int main(void) { return 0; }
