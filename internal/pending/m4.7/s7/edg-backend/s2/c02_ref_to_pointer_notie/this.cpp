#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

void get(int *&p)
    CERASTES_REQUIRES(cerastes::owns_block(p))
    CERASTES_ENSURES(cerastes::owns_block(p));
int *where()
    CERASTES_ENSURES(r, r != NULL && cerastes::owns(*r))
{
    static int s;
    return &s;
}

int *use(int *p)
    CERASTES_REQUIRES(cerastes::owns_block(p))
    CERASTES_ENSURES(r, cerastes::owns_block(r))
{
    int *q = where();
    get(p);
    *q = 3;
    *p = 5;
    CERASTES_CHECK(*q == 3);
    return p;
}
