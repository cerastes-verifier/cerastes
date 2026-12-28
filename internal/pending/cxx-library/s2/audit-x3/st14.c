#include <cerastes.h>
#include <limits.h>
#define S(x) #x
#define XS(x) S(x)
int main(void)
    CERASTES_ENSURES(r, r == 1)
{
    char a[] = XS(SHRT_MAX);
    return sizeof(a) == 6;
}
