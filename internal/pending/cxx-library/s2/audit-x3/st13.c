#include <cerastes.h>
#include <limits.h>
#define S(x) #x
#define XS(x) S(x)
int main(void)
    CERASTES_ENSURES(r, r == 1)
{
    const char *p = XS(SHRT_MAX);
    return *p == 51;
}
