#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

void get(int **out, int *f)
    CERASTES_REQUIRES(cerastes_owns(*out) && cerastes_owns(*f) && cerastes_owns_block(*out))
    CERASTES_ENSURES(cerastes_owns(*out) && cerastes_owns(*f) && cerastes_owns_block(*out) && (*f == 0 || *out == cerastes_old(*out)));
int *where(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
{
    static int s;
    return &s;
}

void use(void)
{
    int *q = where();
}
