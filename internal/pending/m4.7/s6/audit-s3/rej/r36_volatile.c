#include <cerastes.h>
#include <stddef.h>

volatile int * get(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));
volatile int *where(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
{
    static volatile int s;
    return &s;
}
void use(void)
{
    (void)get();
    (void)where();
}
