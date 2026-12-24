#include <cerastes.h>
#include <stddef.h>
struct pair { int a; int b; };
CERASTES_PURE struct pair *idp(struct pair *p)
{
    return p;
}
struct pair *get(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));
struct pair *where(void)
{
    static struct pair s;
    struct pair *g = get();
    s.a = 3;
    g->a = 5;
    CERASTES_CHECK(s.a == 3);
    return idp(&s);
}
