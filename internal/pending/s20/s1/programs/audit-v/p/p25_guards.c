#include <cerastes.h>
#include <stddef.h>
#define LOOP3(i) CERASTES_INVARIANT(0 <= i && i <= 3) CERASTES_DECREASES(3 - i) while (i < 3)
struct P { int x; int y; };
struct S { int a[3]; int n; };
void f(struct S *p, struct S *q)
    CERASTES_REQUIRES((p == NULL || cerastes_owns(*p)) && cerastes_owns(*q) && (p == NULL || p->a[1] == 2))
    CERASTES_ENSURES((p == NULL || cerastes_owns(*p)) && cerastes_owns(*q))
{
  int i = 0;
  LOOP3(i) { q->n = i; i = i + 1; }
  if (p != NULL) {
    CERASTES_CHECK(p->a[1] == 2);
  }
}
void g(struct S *p, struct S *q, int c)
    CERASTES_REQUIRES((c ? cerastes_owns(*p) : cerastes_reads(*p)) && cerastes_owns(*q) && p->a[1] == 2 && p->n == 3)
    CERASTES_ENSURES((c ? cerastes_owns(*p) : cerastes_reads(*p)) && cerastes_owns(*q))
{
  int i = 0;
  LOOP3(i) { q->a[1] = i; i = i + 1; }
  CERASTES_CHECK(p->n == 3);
}
void h(struct S *p, struct S *q, struct S *r)
    CERASTES_REQUIRES(cerastes_reads(*p) && cerastes_reads(*q) && cerastes_owns(*r) && p->a[1] == 2 && q->n == 3)
    CERASTES_ENSURES(cerastes_reads(*p) && cerastes_reads(*q) && cerastes_owns(*r))
{
  int i = 0;
  LOOP3(i) { r->n = i; r->a[0] = i; i = i + 1; }
  CERASTES_CHECK(p->a[1] == 2);
  CERASTES_CHECK(q->n == 3);
}
void k(struct P *v, int n, struct P *q)
    CERASTES_REQUIRES(n >= 2 && n <= 10 && cerastes_owns_range(v, n) && cerastes_owns(*q) && v[1].y == 4 && q->y == 5)
    CERASTES_ENSURES(cerastes_owns_range(v, n) && cerastes_owns(*q))
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n)
  CERASTES_DECREASES(n - i)
  while (i < n) { v[i].x = i; q->x = i; i = i + 1; }
  CERASTES_CHECK(v[1].y == 4);
  CERASTES_CHECK(q->y == 5);
}
int main(void) { return 0; }
