#include <cerastes.h>
int *get(CERASTES_OWNING int *p, CERASTES_OWNING int *q)
CERASTES_REQUIRES(p != 0 && q != 0)
CERASTES_ENSURES(r, cerastes_owns(*r))
{
    return q;
}
int main(void)
{
    int x = 1;
    int y = 2;
    int *r = get(&x, &y);
    *r = 7;
    CERASTES_CHECK(x == 1);
    CERASTES_CHECK(y == 2);
    return 0;
}
