#include <cerastes.h>
int *pick(int c, int *p)
CERASTES_REQUIRES(cerastes_owns(*p))
CERASTES_ENSURES(r, cerastes_owns(*r))
{
    static int s;
    if (c)
    {
        s = 0;
        return &s;
    }
    return p;
}
int main(void)
{
    int x = 1;
    int *q = pick(1, &x);
    *q = 2;
    CERASTES_CHECK(x == 1);
    CERASTES_CHECK(x == 5);
    return 0;
}
