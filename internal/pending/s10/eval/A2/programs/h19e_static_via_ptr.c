#include <cerastes.h>
int *cell(void)
CERASTES_ENSURES(r, cerastes_owns(*r))
{
    static int s = 0;
    return &s;
}
int bump(void)
CERASTES_ENSURES(r, r == 1)
{
    int *q = cell();
    *q = 1;
    return 1;
}
int main(void)
{
    int *p = cell();
    *p = 0;
    int v = *p + bump();
    CERASTES_CHECK(v == 1);
    return 5 / (v == 1) - 5;
}
