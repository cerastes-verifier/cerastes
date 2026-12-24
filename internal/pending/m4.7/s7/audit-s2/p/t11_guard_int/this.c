#include <cerastes.h>
#include <stddef.h>
void refill(int *a, int n)
    CERASTES_REQUIRES(n == 0 || cerastes_owns_block(a))
    CERASTES_ENSURES(n != 0 || cerastes_owns_block(a));
void user(int *a, int n)
    CERASTES_REQUIRES(n == 0 || cerastes_owns_block(a))
    CERASTES_ENSURES(n != 0 || cerastes_owns_block(a))
{
    refill(a, n);
}
int *where(void)
    CERASTES_ENSURES(r, r != NULL)
{
    static int s;
    return &s;
}
