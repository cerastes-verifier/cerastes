#include <cerastes.h>
#include <stddef.h>
#define S(x) #x
#define XS(x) S(x)
int main(void)
    CERASTES_ENSURES(r, r == 42)
{
    return XS(NULL)[6];
}
