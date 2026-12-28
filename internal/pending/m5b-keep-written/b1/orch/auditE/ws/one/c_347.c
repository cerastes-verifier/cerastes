#include <cerastes.h>
#define S_(x) #x
unsigned long f(void) CERASTES_ENSURES(r, r == 18)
{
    char b[sizeof(S_(a _Pragma("once")))];
    return sizeof(b);
}
