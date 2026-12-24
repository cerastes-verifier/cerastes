#include <cerastes.h>
#include <stddef.h>
void keep(int *p)
    CERASTES_REQUIRES(cerastes_live(p))
    CERASTES_ENSURES(cerastes_live(p));
typedef void on_fn(int *p)
    CERASTES_REQUIRES(cerastes_owns(*p))
    CERASTES_ENSURES(cerastes_owns(*p));
void each(on_fn *cb)
    CERASTES_REQUIRES(cb != NULL)
    CERASTES_ENSURES(1 == 1);
static void on(int *p)
    CERASTES_REQUIRES(cerastes_owns(*p))
    CERASTES_ENSURES(cerastes_owns(*p))
{
    *p = 5;
}
static int use(void)
    CERASTES_ENSURES(r, r == 3)
{
    static int s;
    keep(&s);
    s = 3;
    each(on);
    CERASTES_CHECK(s == 3);
    return s;
}
int seen;
int main(void)
{
    int v = use();
    if (v == 3)
    {
        return 0;
    }
    return 1;
}
