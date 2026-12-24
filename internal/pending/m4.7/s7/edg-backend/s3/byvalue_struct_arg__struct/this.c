#include <cerastes.h>
#include <stddef.h>
struct pair { int a; int b; };
struct wrap { struct pair *p; };
void keep2(struct wrap w)
    CERASTES_REQUIRES(w.p != NULL);
struct pair *get(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));
void where(void)
{
    static struct pair s;
    struct pair *g = get();
    s.a = 3;
    g->a = 5;
    CERASTES_CHECK(s.a == 3);
    keep2((struct wrap){&s});
}
