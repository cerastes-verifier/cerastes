#include <cerastes.h>
#include <stddef.h>
struct E { };
E *get(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));
E *where(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
{
    static E s;
    return &s;
}
int use(void)
{
    E *p = get();
    E *q = where();
    return p == q;
}
