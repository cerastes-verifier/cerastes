#include <cerastes.h>
#include <stddef.h>
struct one { int k; };
struct one * get(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(r->k));
int *where(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
{
    static int s;
    return &s;
}
void use(void)
{
    (void)get();
    (void)where();
}
