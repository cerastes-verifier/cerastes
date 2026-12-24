#include <cerastes.h>
#include <stddef.h>
struct one { int k; };
struct one *get(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r) && cerastes_live(r));
struct one *where(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
{
    static struct one s;
    return &s;
}
void use(void)
{
    struct one *r = get();
    struct one *q = where();
    q->k = 3;
    r->k = 5;
    CERASTES_CHECK(q->k == 3);
}
