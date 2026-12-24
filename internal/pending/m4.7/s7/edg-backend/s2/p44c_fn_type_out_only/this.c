#include <cerastes.h>
#include <stddef.h>
typedef void g_t(int **out)
    CERASTES_REQUIRES(cerastes_owns(*out))
    CERASTES_ENSURES(cerastes_owns(*out) && cerastes_owns_block(*out));
int *where(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
{
    static int s;
    return &s;
}
void use(g_t *g)
    CERASTES_REQUIRES(g != NULL)
{
    int *q = where();
    int *p;
    g(&p);
}
