#include <cerastes.h>
int f(int x) CERASTES_REQUIRES(x > 0) CERASTES_ENSURES(r, r == 0);
int f(int x)
{
    return 0;
}
__typeof__(f) h;
int main(void)
{
    int a[1] = {0};
    return a[h(1)];
}
