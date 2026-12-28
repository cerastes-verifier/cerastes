#include <cerastes.h>

unsigned long f()
    CERASTES_ENSURES(r, r == 18)
{
    return __PRETTY_FUNCTION__[9] == (char)102 ? 18 : 0;
}
