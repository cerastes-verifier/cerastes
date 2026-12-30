#include <cerastes.h>
#include <stddef.h>
#define LOOP3(i) CERASTES_INVARIANT(0 <= i && i <= 3) CERASTES_DECREASES(3 - i) while (i < 3)
struct P { int x; int y; };
struct S { int a[3]; int n; };
struct T { struct P a[2]; struct P b; int k; };
void f(struct T *p, struct P *q, int *r)
    CERASTES_REQUIRES(cerastes_owns(*p) && cerastes_owns(*q) && cerastes_owns(*r) && p->b.y == 6 && p->a[1].y == 4 && q->y == 3)
    CERASTES_ENSURES(cerastes_owns(*p) && cerastes_owns(*q) && cerastes_owns(*r))
{
  int i = 0;
  LOOP3(i) { q->x = i; i = i + 1; }
  CERASTES_CHECK(q->y == 3);
  CERASTES_CHECK(p->a[1].y == 4);
  CERASTES_CHECK(p->b.y == 6);
}
int main(void) { return 0; }
