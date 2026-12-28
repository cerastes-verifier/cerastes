#include <cerastes.h>

unsigned long f()
    CERASTES_ENSURES(r, r == 18)
{
    return __builtin_strlen(__PRETTY_FUNCTION__) + 1;
}
