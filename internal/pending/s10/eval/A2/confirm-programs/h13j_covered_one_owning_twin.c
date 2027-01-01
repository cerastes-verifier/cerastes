#include <cerastes.h>
int *get(CERASTES_OWNING int *p)
CERASTES_REQUIRES(p != 0)
CERASTES_ENSURES(r, cerastes_owns(*r))
{
    return p;
}
int main(void)
{
    int x = 1;
    int *r = get(&x);
    *r = 7;
    CERASTES_CHECK(x == 7);
    return 5 / (x == 7) - 5;
}
