#include <cerastes.h>
#define S_(x) #x
#define XS(x) S_(x)
#define TRAIL(x) x post
unsigned long f(void) CERASTES_ENSURES(r, r == 9)
{
    char b[sizeof(XS(a TRAIL() b))];
    return sizeof(b);
}
