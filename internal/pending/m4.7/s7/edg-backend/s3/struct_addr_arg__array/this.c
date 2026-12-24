#include <cerastes.h>
#include <stddef.h>
struct wrap { int *p; };
void keep3(struct wrap *w)
    CERASTES_REQUIRES(cerastes_owns(*w))
    CERASTES_ENSURES(cerastes_owns(*w));
int *get(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));
void where(void)
{
    static int s[2];
    int *g = get();
    s[0] = 3;
    *g = 5;
    CERASTES_CHECK(s[0] == 3);
    struct wrap w;
    w.p = s;
    keep3(&w);
}
