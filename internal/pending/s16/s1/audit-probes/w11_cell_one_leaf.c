#include <cerastes.h>
#include <stdlib.h>
struct one { int x; };
int *make(CERASTES_OWNING int *p, CERASTES_OWNING struct one *s)
    CERASTES_REQUIRES(p != NULL && s != NULL)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r) && *r == 5);
void right(void)
{
  int c = 0;
  struct one v = {0};
  int *q = make(&c, &v);
  CERASTES_CHECK(*q == 5);
}
