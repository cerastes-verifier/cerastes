#include <cerastes.h>
#include <limits.h>
#define S(x) #x
#define XS(x) S(x)
enum { N = sizeof(XS(INT_MIN)) };
int main(void)
    CERASTES_ENSURES(r, r == 17)
{
    return N;
}
