#include <cerastes.h>
#include <stddef.h>
void refill(CERASTES_OWNING int *a, int **out)
    CERASTES_REQUIRES(cerastes_owns(*out))
    CERASTES_ENSURES(cerastes_owns(*out) && *out == cerastes_old(a) && cerastes_owns_block(*out));
void user(int *a, int **out)
    CERASTES_REQUIRES(cerastes_owns(*out) && cerastes_owns_block(a))
    CERASTES_ENSURES(cerastes_owns(*out) && cerastes_owns_block(*out))
{
    refill(a, out);
}
int *where(void)
    CERASTES_ENSURES(r, r != NULL)
{
    static int s;
    return &s;
}
