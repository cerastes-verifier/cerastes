#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>
struct buf { int *data CERASTES_OWNING; long n; };
struct one { const int x; int y; };
void eat(const int *p) CERASTES_REQUIRES(cerastes_reads(*p));
void look(const int *p) CERASTES_REQUIRES(cerastes_reads(*p)) CERASTES_ENSURES(cerastes_reads(*p));
int *get(void) CERASTES_ENSURES(r, r == NULL || cerastes_owns_block(r));
CERASTES_PURE bool nn(int i, const int *a, int n) { return !(0 <= i && i < n) || a[i] >= 0; }
CERASTES_PURE bool ng(int i, const int *a, int n) { return !(0 <= i && i < n) || a[i] < 0; }
CERASTES_PURE int cnt(const int *a, int n) CERASTES_REQUIRES(0 <= n && cerastes_reads_range(a, n) && cerastes_forall(nn, a, n)) { return n; }
struct S { int a[3]; int b[3]; };
void f(struct S *s, int n) CERASTES_REQUIRES(cerastes_owns(*s)) CERASTES_ENSURES(cerastes_owns(*s))
{
  int *p = s->a;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 6 && s->a <= p && p <= s->a + 3)
  CERASTES_DECREASES(6 - i)
  while (p < s->a + 3 && i < 6) { *p = 0; p++; i++; } // wrong: at the end of `a` the order is not decided
}
int main(void) { return 0; }
