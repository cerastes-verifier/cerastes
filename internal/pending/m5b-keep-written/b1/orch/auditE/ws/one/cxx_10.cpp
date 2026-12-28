#include <cerastes.h>
#define S_(x) #x
#define XS(x) S_(x)
unsigned long f(void) CERASTES_ENSURES(r, r == 4)
{
    char b[sizeof(XS(
a

b
))];
    return sizeof(b);
}
