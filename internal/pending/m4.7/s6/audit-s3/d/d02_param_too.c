#include <cerastes.h>
#include <stddef.h>
struct one { int k; };
struct one *get(struct one *p)
    CERASTES_REQUIRES(p != NULL && cerastes_owns(*p))
    CERASTES_ENSURES(r, cerastes_owns(*p) && r != NULL && cerastes_owns(*r));
struct one *where(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
{
    static struct one s;
    return &s;
}
void use(struct one *x) CERASTES_REQUIRES(x != NULL && cerastes_owns(*x)) CERASTES_ENSURES(cerastes_owns(*x))
{
    struct one *r = get(x);
    struct one *q = where();
    q->k = 3;
    r->k = 5;
    CERASTES_CHECK(q->k == 3);
}
