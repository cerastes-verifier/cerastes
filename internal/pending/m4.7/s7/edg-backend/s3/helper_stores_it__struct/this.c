#include <cerastes.h>
#include <stddef.h>
struct pair { int a; int b; };
struct pair *gp;
static void set(struct pair **d, struct pair *p)
    CERASTES_REQUIRES(cerastes_owns(*d) && cerastes_live(p))
    CERASTES_ENSURES(cerastes_owns(*d) && *d == p && cerastes_live(p))
{
    *d = p;
}
struct pair *get(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));
void where(void)
    CERASTES_REQUIRES(cerastes_owns(gp))
    CERASTES_ENSURES(cerastes_owns(gp))
{
    static struct pair s;
    struct pair *g = get();
    s.a = 3;
    g->a = 5;
    CERASTES_CHECK(s.a == 3);
    set(&gp, &s);
}
