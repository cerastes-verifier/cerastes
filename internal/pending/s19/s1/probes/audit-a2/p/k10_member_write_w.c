#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>
struct S { int a; int b; };
struct big { struct S s; int y; };
int *pick(int *a)
    CERASTES_REQUIRES(cerastes_owns(*a))
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));
void f(struct S *p)
    CERASTES_REQUIRES(cerastes_owns(*p))
    CERASTES_ENSURES(cerastes_owns(p->b))
{
  int *r = pick(&p->a);
  *r = 1;
  p->a = 2;
}
