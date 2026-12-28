#include <cerastes.h>

unsigned long f()
    CERASTES_ENSURES(r, r == 18)
{
    const char *p = __builtin_FUNCTION(); return p[0] == (char)102 ? 18 : 0;
}
