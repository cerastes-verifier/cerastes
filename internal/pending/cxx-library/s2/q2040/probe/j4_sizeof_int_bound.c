#include <cerastes.h>
#include <limits.h>
#define S(x) #x
#define XS(x) S(x)
int main(void)
    CERASTES_ENSURES(r, r == 17)
{
    int a[sizeof(XS(INT_MIN))] = {0};
    return sizeof(a) / sizeof(a[0]);
}
