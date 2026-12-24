#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

void get(int **out)
    CERASTES_REQUIRES(cerastes_owns(*out))
    CERASTES_ENSURES(cerastes_owns(*out) && cerastes_owns_block(*out));
int *where(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
{
    static int s;
    return &s;
}

void use(void)
{
    int *q = where();
    int *p;
    get(&p);
    *q = 3;
    *p = 5;
    CERASTES_CHECK(*q == 3);
}
