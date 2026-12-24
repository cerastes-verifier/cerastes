#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

struct Box
{
    CERASTES_OWNING int *p;
    void refill()
        CERASTES_REQUIRES(cerastes::owns(*this))
        CERASTES_ENSURES(cerastes::owns(*this));
};
int *where()
    CERASTES_ENSURES(r, r != NULL && cerastes::owns(*r))
{
    static int s;
    return &s;
}

void use(Box *o)
    CERASTES_REQUIRES(cerastes::owns(*o))
    CERASTES_ENSURES(cerastes::owns(*o))
{
    int *q = where();
    o->refill();
    if (o->p != NULL)
    {
        *q = 3;
        *o->p = 5;
        CERASTES_CHECK(*q == 3);
    }
}
