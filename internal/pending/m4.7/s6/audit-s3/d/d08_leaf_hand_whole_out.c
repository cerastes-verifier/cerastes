#include <cerastes.h>
#include <stddef.h>
struct one { int k; };
struct one *get(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));
int *where(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
{
    static struct one s;
    return &s.k;
}
void use(void)
{
    struct one *r = get();
    int *q = where();
    *q = 3;
    r->k = 5;
    CERASTES_CHECK(*q == 3);
}
