#include <cerastes.h>
#include <stddef.h>
struct pair { int a; int b; };
struct pair *get(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));
void where(struct pair **out)
    CERASTES_REQUIRES(cerastes_owns(*out))
    CERASTES_ENSURES(cerastes_owns(*out))
{
    static struct pair s;
    struct pair *g = get();
    s.a = 3;
    g->a = 5;
    CERASTES_CHECK(s.a == 3);
    *out = &s;
}
