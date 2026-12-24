#include <cerastes.h>
#include <stddef.h>
struct one { int k; };
int * get(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*(struct one *)r));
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
