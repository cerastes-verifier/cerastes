#include <cerastes.h>
#include <stddef.h>
typedef int una __attribute__((aligned(1)));
una * get(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));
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
