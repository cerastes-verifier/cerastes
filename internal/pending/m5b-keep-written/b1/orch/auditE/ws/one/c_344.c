#include <cerastes.h>
#define S_(x) #x
unsigned long f(void) CERASTES_ENSURES(r, r == 5)
{
    char b[sizeof(S_("a\
b"))];
    return sizeof(b);
}
