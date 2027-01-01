#include <cerastes.h>
int *get(CERASTES_OWNING int *p, CERASTES_OWNING int *q)
CERASTES_ENSURES(r, r == q && (r == 0 || cerastes_owns(*r)))
{
    return q;
}
int main(void)
{
    int x = 1;
    int y = 2;
    int *r = get(&x, &y);
    *r = 7;
    CERASTES_CHECK(x == 1 && y == 7);
    return 0;
}
