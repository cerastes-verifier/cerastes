#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

void get([[cerastes::owning]] int *&p);
int *where()
    CERASTES_ENSURES(r, r != NULL && cerastes::owns(*r))
{
    static int s;
    return &s;
}

void use(int *p)
{
    int *q = where();
    get(p);
}
