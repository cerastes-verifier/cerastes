#include <cerastes.h>
#include <stddef.h>
struct pair { int a; int b; };
void keep(struct pair *p)
    CERASTES_REQUIRES(cerastes_live(p))
    CERASTES_ENSURES(cerastes_live(p));
struct pair *get(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));
void where(void)
{
    static struct pair s;
    struct pair *g = get();
    s.a = 3;
    g->a = 5;
    CERASTES_CHECK(s.a == 3);
    struct pair *p = &s;
    keep(p);
}
