#include <cerastes.h>
#include <stddef.h>
struct one { int k; };
struct one *get(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r) && r->k == 0);
struct one *where(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
{
    static struct one s;
    return &s;
}
void use(void)
{
    struct one *q = where();
    q->k = 3;
    struct one *r = get();
    CERASTES_CHECK(r->k == 0);
    CERASTES_CHECK(q->k == 3);
}
