#include <cerastes.h>

unsigned long f()
    CERASTES_ENSURES(r, r == 18)
{
    char a[sizeof(__PRETTY_FUNCTION__)] = {}; a[17] = 3; return sizeof(a);
}
