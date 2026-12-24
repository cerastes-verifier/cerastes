#include <cerastes.h>
#include <stddef.h>
struct pair { int a; int b; }; typedef int ma __attribute__((may_alias, aligned(1)));
ma * get(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));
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
