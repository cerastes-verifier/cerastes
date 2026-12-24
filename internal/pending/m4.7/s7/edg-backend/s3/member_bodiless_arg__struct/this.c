#include <cerastes.h>
#include <stddef.h>
struct pair { int a; int b; };
void keep(int *p)
    CERASTES_REQUIRES(cerastes_live(p))
    CERASTES_ENSURES(cerastes_live(p));
int *get(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));
void where(void)
{
    static struct pair s;
    int *g = get();
    s.a = 3;
    *g = 5;
    CERASTES_CHECK(s.a == 3);
    keep(&s.a);
}
