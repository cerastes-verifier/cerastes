#include <cerastes.h>
#include <stddef.h>
#define LOOP3(i) CERASTES_INVARIANT(0 <= i && i <= 3) CERASTES_DECREASES(3 - i) while (i < 3)
struct P { int x; int y; };
struct S { int a[3]; int n; };
struct T { struct P a[2]; struct P c[2]; };
void f(struct T *p, struct T *q)
    CERASTES_REQUIRES(cerastes_owns(*p) && cerastes_owns(*q) && p->c[1].x == 7 && q->c[0].x == 8 && q->a[1].y == 9)
    CERASTES_ENSURES(cerastes_owns(*p) && cerastes_owns(*q))
{
  int i = 0;
  LOOP3(i) { p->a[0].x = i; i = i + 1; }
  CERASTES_CHECK(p->c[1].x == 7);
  CERASTES_CHECK(q->c[0].x == 8);
  CERASTES_CHECK(q->a[1].y == 9);
}
int main(void) { return 0; }
