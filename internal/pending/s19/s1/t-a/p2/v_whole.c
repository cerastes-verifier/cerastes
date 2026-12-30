#include <cerastes.h>
struct S { int a; int b; };
void init(int *k)
    CERASTES_REQUIRES(cerastes_owns(*k))
    CERASTES_ENSURES(cerastes_owns(*k));
void c2(struct S *p)
    CERASTES_REQUIRES(cerastes_owns(p->a) && cerastes_owns(p->b))
    CERASTES_ENSURES(cerastes_owns(p->a) && cerastes_owns(p->b));
void f(struct S *p)
    CERASTES_REQUIRES(cerastes_owns(p->a) && cerastes_owns(p->b))
    CERASTES_ENSURES(cerastes_owns(p->a) && cerastes_owns(p->b))
{
  int k = 0;
  init(&k);
  c2(p);
  k = 1;
}
