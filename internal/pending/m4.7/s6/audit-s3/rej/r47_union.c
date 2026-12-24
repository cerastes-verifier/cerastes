#include <cerastes.h>
#include <stddef.h>
union u { int a; int b; };
union u * get(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));
union u *where(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
{
    static union u s;
    return &s;
}
void use(void)
{
    (void)get();
    (void)where();
}
