#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>
struct S { int a; int b; };
struct big { struct S s; int y; };
typedef int *pick_t(int *a)
    CERASTES_REQUIRES(cerastes_owns(*a))
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));
static int *same(int *a)
    CERASTES_REQUIRES(cerastes_owns(*a))
    CERASTES_ENSURES(r, r == a && cerastes_owns(*a))
{
  return a;
}
void f(pick_t *k, struct S *p, int *y)
    CERASTES_REQUIRES(k != NULL && cerastes_owns(*p) && cerastes_owns(*y))
    CERASTES_ENSURES(cerastes_owns(*p) && cerastes_owns(*y))
{
  int *r = k(y);
  *r = 1;
}
