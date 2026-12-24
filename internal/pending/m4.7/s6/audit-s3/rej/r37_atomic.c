#include <cerastes.h>
#include <stddef.h>

_Atomic int * get(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));
_Atomic int *where(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
{
    static _Atomic int s;
    return &s;
}
void use(void)
{
    (void)get();
    (void)where();
}
