#include <cerastes.h>
#include <stddef.h>

int ** get(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r) && *r != NULL && cerastes_owns(**r));
int * *where(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
{
    static int * s;
    return &s;
}
void use(void)
{
    (void)get();
    (void)where();
}
