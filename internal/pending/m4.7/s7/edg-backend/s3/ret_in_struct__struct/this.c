#include <cerastes.h>
#include <stddef.h>
struct pair { int a; int b; };
struct wrap { struct pair *p; };
struct pair *get(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));
struct wrap where(void)
{
    static struct pair s;
    struct pair *g = get();
    s.a = 3;
    g->a = 5;
    CERASTES_CHECK(s.a == 3);
    struct wrap w;
    w.p = &s;
    return w;
}
