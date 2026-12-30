#include <cerastes.h>
#include <stddef.h>
#define LOOP3(i) CERASTES_INVARIANT(0 <= i && i <= 3) CERASTES_DECREASES(3 - i) while (i < 3)
struct P { int x; int y; };
struct S { int a[3]; int n; };
struct N { struct N *next; int x; int y; };
void f(struct N *p, struct N *q)
    CERASTES_REQUIRES(cerastes_owns(*p) && cerastes_owns(*p->next) && cerastes_owns(*q) && q->y == 3 && p->y == 4 && p->next->y == 5)
    CERASTES_ENSURES(cerastes_owns(*p) && cerastes_owns(*p->next) && cerastes_owns(*q))
{
  int i = 0;
  LOOP3(i) { p->next->x = i; i = i + 1; }
  CERASTES_CHECK(q->y == 3);
  CERASTES_CHECK(p->y == 4);
  CERASTES_CHECK(p->next->y == 5);
}
void g(struct N *p, struct N *q)
    CERASTES_REQUIRES(cerastes_owns(*p) && cerastes_owns(*p->next) && cerastes_owns(*q) && q->y == 3 && p->y == 4 && p->next->y == 5)
    CERASTES_ENSURES(cerastes_owns(*p) && cerastes_owns(*q))
{
  int i = 0;
  LOOP3(i) { p->x = i; p->next = q; i = i + 1; }
  CERASTES_CHECK(p->y == 4);
}
int main(void) { return 0; }
