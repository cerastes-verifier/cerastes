#include <cerastes.h>
int *slot(int i)
CERASTES_REQUIRES(0 <= i && i < 4)
CERASTES_ENSURES(r, cerastes_owns(*r))
{
    static int a[4];
    return &a[i];
}
int main(void)
{
    int *p = slot(1);
    int *q = slot(1);
    *p = 1;
    *q = 2;
    CERASTES_CHECK(*p == 1);
    return 0;
}
