#include <cerastes.h>
#include <stddef.h>
void refill(int *a, int *b)
    CERASTES_REQUIRES(cerastes_owns_block(a) && a == b)
    CERASTES_ENSURES(cerastes_owns_block(b));
void user(int *a, int *b)
    CERASTES_REQUIRES(cerastes_owns_block(a) && a == b)
    CERASTES_ENSURES(cerastes_owns_block(b))
{
    refill(a, b);
}
int *where(void)
    CERASTES_ENSURES(r, r != NULL)
{
    static int s;
    return &s;
}
