#include <cerastes.h>

unsigned long f()
    CERASTES_ENSURES(r, r == 18)
{
    const char *p = __PRETTY_FUNCTION__; return p[9] == 0 ? 0 : 18;
}
