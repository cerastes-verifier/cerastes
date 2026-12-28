#include <cerastes.h>

unsigned long f()
    CERASTES_ENSURES(r, r == 3)
{
    char a[sizeof("ab")] = {}; return sizeof(a);
}
