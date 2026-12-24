#include <cerastes.h>
#include <stddef.h>
int *get(void) CERASTES_ENSURES(r, r != NULL && cerastes_owns(r[1]));
int *where(void) CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
{ static int s; return &s; }
int use(void)
{
    int *p = get();
    int *q = where();
    *q = 3;
    p[1] = 5;
    CERASTES_CHECK(*q == 3);
    return *q;
}
