#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>
struct S { int a; int b; };
struct big { struct S s; int y; };
int *pick(int *a)
    CERASTES_REQUIRES(cerastes_owns(*a))
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));
void f(struct big *b)
    CERASTES_REQUIRES(cerastes_owns(b->s) && cerastes_owns(b->y))
    CERASTES_ENSURES(cerastes_owns(b->s))
{
  int *r = pick(&b->y);
  *r = 1;
  CERASTES_CHECK(0);
}
