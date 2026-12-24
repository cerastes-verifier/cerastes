#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

int &get()
    CERASTES_ENSURES(r, cerastes::owns_block(&r));
int *where()
    CERASTES_ENSURES(r, r != NULL && cerastes::owns(*r))
{
    static int s;
    return &s;
}

void use()
{
    int *q = where();
    int &p = get();
    *q = 3;
    p = 5;
    CERASTES_CHECK(*q == 3);
    delete &p;
}
