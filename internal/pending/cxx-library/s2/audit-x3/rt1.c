#include <cerastes.h>
#include <stddef.h>
#define N _SIZE_T_DEFINED
#define D(x) defined(x)
#define H D(N)
int main(void)
    CERASTES_ENSURES(r, r == 1)
{
#if H
    return 2;
#else
    return 1;
#endif
}
