#include <cerastes.h>
#ifndef INT_MAX
#define INT_MAX 2147483647
#endif
#define CAT(a, b) a##b
int main(void)
    CERASTES_ENSURES(r, r == 1)
{
    int CAT(x, 1) = INT_MAX;
    return x1 > 1;
}
