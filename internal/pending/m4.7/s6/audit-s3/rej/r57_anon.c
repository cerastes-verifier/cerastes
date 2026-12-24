#include <cerastes.h>
#include <stddef.h>
struct x { int a; struct { int b; }; };
int * get(void)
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
