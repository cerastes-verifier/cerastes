#include <cerastes.h>
#define S_(x) #x
unsigned long f(void) CERASTES_ENSURES(r, r == 7)
{
    char b[sizeof(S_("\n\t"))];
    return sizeof(b);
}
