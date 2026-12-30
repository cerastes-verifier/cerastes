#include <cerastes.h>
struct S { int a; int b; };
void init(int *k)
    CERASTES_REQUIRES(cerastes_owns(*k))
    CERASTES_ENSURES(cerastes_owns(*k));
void c1(int *q)
    CERASTES_REQUIRES(cerastes_owns(*q))
    CERASTES_ENSURES(cerastes_owns(*q));
void f(struct S *p)
    CERASTES_REQUIRES(cerastes_owns(p->a) && cerastes_owns(p->b))
    CERASTES_ENSURES(cerastes_owns(p->a) && cerastes_owns(p->b))
{
  int k = 0;
  init(&k);
  c1(&p->a);
  k = 1;
}
