#include <cerastes.h>
int *cell(int c)
CERASTES_ENSURES(r, cerastes_owns(*r))
{
    static int s1;
    static int s2;
    if (c)
    {
        return &s1;
    }
    return &s2;
}
int main(void)
{
    int *p = cell(1);
    int *q = cell(1);
    *p = 1;
    *q = 2;
    CERASTES_CHECK(*p == 1);
    return 0;
}
