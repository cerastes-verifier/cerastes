#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

void get(int *p, int *f)
    CERASTES_REQUIRES(cerastes_owns(*f) && (*f == 0 || cerastes_owns_block(p)))
    CERASTES_ENSURES(cerastes_owns(*f) && (*f == 0 || cerastes_owns_block(p)));
int *where(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
{
    static int s;
    return &s;
}

void use(void)
{
    int flag = 0;
    int *q = where();
    get(q, &flag);
    if (flag != 0)
    {
        *q = 3;
        free(q);
    }
}
