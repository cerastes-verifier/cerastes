#include <cerastes.h>
#include <stddef.h>
struct one { int k; };
struct one * get(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r) && cerastes_owns(r->k));
struct one *where(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
{
    static struct one s;
    return &s;
}
void use(void)
{
    (void)get();
    (void)where();
}
