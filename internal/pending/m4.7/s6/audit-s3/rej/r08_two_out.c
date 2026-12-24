#include <cerastes.h>
#include <stddef.h>
struct pair { int a; int b; };
struct pair * get(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(r->a) && cerastes_owns(r->b));
struct pair *where(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
{
    static struct pair s;
    return &s;
}
void use(void)
{
    (void)get();
    (void)where();
}
