#include <cerastes.h>
#include <stddef.h>
int g1; int g2;
int * *get(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));
int * *where(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
{
    static int * s;
    return &s;
}
void use(void)
{
    int * *r = get();
    int * *q = where();
    *q = &g1;
    *r = &g2;
    CERASTES_CHECK(*q == &g1);
}
