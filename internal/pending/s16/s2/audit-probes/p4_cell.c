#include <cerastes.h>
#include <stdlib.h>
int *make(int *p, int c)
    CERASTES_REQUIRES(p != NULL && cerastes_owns(*p))
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
    CERASTES_ENSURES(r, (c ? *p : *r) == 5);
void use(void)
{
  int v = 0;
  int *q = make(&v, 0);
}
