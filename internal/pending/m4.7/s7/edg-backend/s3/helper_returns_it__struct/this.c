#include <cerastes.h>
#include <stddef.h>
struct pair { int a; int b; };
static struct pair *id(struct pair *p)
    CERASTES_REQUIRES(cerastes_live(p))
    CERASTES_ENSURES(r, r == p && cerastes_live(p))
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
    return id(&s);
}
