#include <cerastes.h>
#include <stddef.h>

struct S {
  int a;
  int b;
};

int *pick0(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));

void f(struct S *p, int *y)
    CERASTES_REQUIRES(cerastes_owns(*p) && cerastes_owns(*y))
    CERASTES_ENSURES(cerastes_owns(*p))
{
  int *r = pick0();
  *r = 1;
  (void)y;
}
