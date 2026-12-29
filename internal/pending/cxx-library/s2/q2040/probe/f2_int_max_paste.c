#include <cerastes.h>
#include <limits.h>
#define CAT_(a, b) a##b
#define CAT(a, b) CAT_(a, b)
int main(void)
    CERASTES_ENSURES(r, r == 1)
{
    int v_2147483647 = 1;
    int v_0x7fffffff = 2;
    return CAT(v_, INT_MAX);
}
