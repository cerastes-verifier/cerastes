#include <cerastes.h>
#include <limits.h>
#define S(x) #x
#define XS(x) S(x)
enum { K = sizeof(XS(SHRT_MAX)) };
int main(void)
    CERASTES_ENSURES(r, r == 1)
{
    return K == 6;
}
