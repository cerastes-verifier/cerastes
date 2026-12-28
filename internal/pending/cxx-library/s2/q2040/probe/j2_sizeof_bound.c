#include <cerastes.h>
#include <limits.h>
#define S(x) #x
#define XS(x) S(x)
int main(void)
    CERASTES_ENSURES(r, r == 18)
{
    char a[sizeof(XS(INT_MIN))];
    return sizeof(a);
}
