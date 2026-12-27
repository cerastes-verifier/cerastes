#include <cerastes.h>
#define S_(x) #x
unsigned long f(void) CERASTES_ENSURES(r, r == 9)
{
    char b[sizeof(S_("\u00e9"))];
    return sizeof(b);
}
