#include <cerastes.h>
#include <stddef.h>

_BitInt(100) * get(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));
_BitInt(100) *where(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
{
    static _BitInt(100) s;
    return &s;
}
void use(void)
{
    (void)get();
    (void)where();
}
