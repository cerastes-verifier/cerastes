#include <cerastes.h>
#include <stddef.h>
void set(int **pp) CERASTES_REQUIRES(pp != NULL && cerastes_owns(*pp) && *pp != NULL && cerastes_owns(**pp))
  CERASTES_ENSURES(cerastes_owns(*pp) && *pp != NULL && cerastes_owns(**pp));
int *where(void) CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
{ static int s; return &s; }
int use(void)
{
    int x = 0;
    int *p = &x;
    set(&p);
    int *q = where();
    *q = 3;
    *p = 5;
    CERASTES_CHECK(*q == 3);
    return *q;
}
