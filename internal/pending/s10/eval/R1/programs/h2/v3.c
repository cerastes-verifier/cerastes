#include <cerastes.h>
static int f(void)
    CERASTES_ENSURES(r, r == 0)
{
    extern int a[2];
    return a[1];
}
int main(void)
{
    extern int a[5];
    return a[4] + f();
}
int a[2] = {0, 0};
