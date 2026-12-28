#include <cerastes.h>
#define S_(x) #x
#define XS(x) S_(x)
#define EMPTY
#define FL(x) [x]
unsigned long f(void) CERASTES_ENSURES(r, r == 7)
{
    char b[sizeof(XS(FL EMPTY (1)))];
    return sizeof(b);
}
