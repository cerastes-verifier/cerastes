#include <cerastes.h>
#include <limits.h>
#define S(x) #x
#define XS(x) S(x)
static_assert(sizeof(XS(INT_MIN)) == 17, "");
int main(void)
    CERASTES_ENSURES(r, r == 1)
{
    return 1;
}
