#include <cerastes.h>
int *cell(void)
CERASTES_ENSURES(r, cerastes_owns(*r))
{
    static int s;
    s = 3;
    return &s;
}
int main(void)
{
    int *p = cell();
    *p = 1;
    int *q = cell();
    CERASTES_CHECK(*p == 1);
    return 0;
}
