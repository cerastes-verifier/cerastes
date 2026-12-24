#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

struct wrap
{
    int *p;
};
void get(struct wrap w)
    CERASTES_REQUIRES(cerastes_owns_block(w.p))
    CERASTES_ENSURES(cerastes_owns_block(w.p));
int *where(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
{
    static int s;
    return &s;
}

void use(struct wrap w)
    CERASTES_REQUIRES(cerastes_owns_block(w.p))
    CERASTES_ENSURES(cerastes_owns_block(w.p))
{
    int *q = where();
    get(w);
    *q = 3;
    *w.p = 5;
    CERASTES_CHECK(*q == 3);
}
