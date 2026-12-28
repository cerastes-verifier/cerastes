#include <stddef.h>
#include <cerastes.h>
#define S_(x) #x
#define XS(x) S_(x)
unsigned long f(void) CERASTES_ENSURES(r, r == 11)
{
    return sizeof(XS(NULL));
}
unsigned long g(void) CERASTES_ENSURES(r, r == 5)
{
    return sizeof(XS(NULL));
}
