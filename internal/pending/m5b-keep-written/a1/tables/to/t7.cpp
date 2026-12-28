#include <cerastes.h>

unsigned long f()
    CERASTES_ENSURES(r, r == 6)
{
    return __LINE__;
}
