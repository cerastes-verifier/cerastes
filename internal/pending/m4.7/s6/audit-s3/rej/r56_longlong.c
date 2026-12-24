#include <cerastes.h>
#include <stddef.h>
struct x { long a; long long b; };
long * get(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));
struct x *where(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
{
    static struct x s;
    return &s;
}
void use(void)
{
    (void)get();
    (void)where();
}
