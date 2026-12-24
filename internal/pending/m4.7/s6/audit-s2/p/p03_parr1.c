#include <cerastes.h>
#include <stddef.h>
int (*get(void))[1] CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));
int *where(void) CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
{ static int s; return &s; }
int use(void)
{
    int (*p)[1] = get();
    int *q = where();
    *q = 3;
    (*p)[0] = 5;
    CERASTES_CHECK(*q == 3);
    return *q;
}
