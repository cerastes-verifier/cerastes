#include <cerastes.h>
int *get(int c)
CERASTES_ENSURES(r, cerastes_owns(*r))
{
    static int a;
    static int b;
    return c ? &a : &b;
}
int main(void)
{
    *get(1) = 7;
    return 0;
}
