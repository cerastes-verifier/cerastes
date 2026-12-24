#include <cerastes.h>
#include <stddef.h>
typedef int row[1];
row *get(void) CERASTES_ENSURES(r, r != NULL && cerastes_owns((*r)[0]));
int *where(void) CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
{ static int s; return &s; }
int use(void)
{
    row *p = get();
    int *q = where();
    *q = 3;
    (*p)[0] = 5;
    CERASTES_CHECK(*q == 3);
    return *q;
}
