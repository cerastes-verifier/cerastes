#include <cerastes.h>
struct pair
{
    int a;
    int b;
};
int *part(int c)
CERASTES_ENSURES(r, cerastes_owns(*r))
{
    static struct pair s;
    if (c)
    {
        return &s.b;
    }
    return &s.a;
}
int main(void)
{
    int *p = part(1);
    int *q = part(1);
    *p = 1;
    *q = 2;
    CERASTES_CHECK(*p == 1);
    return 0;
}
