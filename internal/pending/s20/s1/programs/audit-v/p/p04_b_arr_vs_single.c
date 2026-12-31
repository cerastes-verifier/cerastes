#include <cerastes.h>
#include <stddef.h>
#define LOOP3(i) CERASTES_INVARIANT(0 <= i && i <= 3) CERASTES_DECREASES(3 - i) while (i < 3)
struct P { int x; int y; };
struct S { int a[3]; int n; };
struct T { struct P a[2]; struct P b; int k; };
void f(struct T *p)
    CERASTES_REQUIRES(cerastes_owns(*p) && p->a[1].x == 7)
    CERASTES_ENSURES(cerastes_owns(*p))
{
  int i = 0;
  LOOP3(i) { p->b.x = i; i = i + 1; }
  CERASTES_CHECK(p->a[1].x == 7);
}
void g(struct T *p)
    CERASTES_REQUIRES(cerastes_owns(*p) && p->b.x == 5 && p->k == 6)
    CERASTES_ENSURES(cerastes_owns(*p))
{
  int i = 0;
  LOOP3(i) { p->a[0].x = i; i = i + 1; }
  CERASTES_CHECK(p->b.x == 5);
  CERASTES_CHECK(p->k == 6);
}
int main(void) { return 0; }
