#include <cerastes.h>
#include <stddef.h>
#define LOOP3(i) CERASTES_INVARIANT(0 <= i && i <= 3) CERASTES_DECREASES(3 - i) while (i < 3)
struct P { int x; int y; };
struct S { int a[3]; int n; };
struct W { struct S t; int k; };
struct W gw;
void f(struct W *p)
    CERASTES_REQUIRES(cerastes_owns(p->t.a) && cerastes_owns(p->t.n) && cerastes_owns(p->k) && p->t.a[1] == 2)
    CERASTES_ENSURES(cerastes_owns(p->t.a) && cerastes_owns(p->t.n) && cerastes_owns(p->k))
{
  int i = 0;
  LOOP3(i) { p->t.n = i; p->k = i; i = i + 1; }
  CERASTES_CHECK(p->t.a[1] == 2);
}
void g(void)
    CERASTES_REQUIRES(cerastes_owns(gw.t.a) && cerastes_owns(gw.t.n) && cerastes_owns(gw.k) && gw.t.a[1] == 2)
    CERASTES_ENSURES(cerastes_owns(gw.t.a) && cerastes_owns(gw.t.n) && cerastes_owns(gw.k))
{
  int i = 0;
  LOOP3(i) { gw.t.n = i; gw.k = i; i = i + 1; }
  CERASTES_CHECK(gw.t.a[1] == 2);
}
void h(void)
    CERASTES_REQUIRES(cerastes_owns(gw.t) && cerastes_owns(gw.k) && gw.t.a[1] == 2)
    CERASTES_ENSURES(cerastes_owns(gw.t) && cerastes_owns(gw.k))
{
  int i = 0;
  LOOP3(i) { gw.t.a[0] = i; gw.k = i; i = i + 1; }
  CERASTES_CHECK(gw.t.a[1] * 0 == 0);
}
int main(void) { return 0; }
