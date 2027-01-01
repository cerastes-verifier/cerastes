#include <cerastes.h>
int *cell(void)
CERASTES_ENSURES(r, cerastes_owns(*r))
{
    static int s;
    return &s;
}
int *outer(void)
CERASTES_ENSURES(r, cerastes_owns(*r))
{
    return cell();
}
int main(void)
{
    int *p = cell();
    int *q = outer();
    *p = 1;
    *q = 2;
    CERASTES_CHECK(*p == 1);
    return 0;
}
