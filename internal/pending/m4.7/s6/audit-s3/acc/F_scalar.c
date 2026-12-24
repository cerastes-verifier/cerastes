#include <cerastes.h>
#include <stddef.h>

typedef int *getter_t(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));
int *where(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
{
    static int s;
    return &s;
}
void use(getter_t *get) CERASTES_REQUIRES(get != NULL)
{
    int *r = get();
    int *q = where();
    *q = 3;
    *r = 5;
    CERASTES_CHECK(*q == 3);
}
