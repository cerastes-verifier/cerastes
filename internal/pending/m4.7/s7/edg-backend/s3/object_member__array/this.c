#include <cerastes.h>
#include <stddef.h>
struct wrap { int *p; };
int *get(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));
void where(struct wrap *w)
    CERASTES_REQUIRES(cerastes_owns(*w))
    CERASTES_ENSURES(cerastes_owns(*w))
{
    static int s[2];
    int *g = get();
    s[0] = 3;
    *g = 5;
    CERASTES_CHECK(s[0] == 3);
    w->p = s;
}
