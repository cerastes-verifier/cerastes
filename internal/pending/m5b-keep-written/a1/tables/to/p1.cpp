#include <cerastes.h>

unsigned long f()
    CERASTES_ENSURES(r, r == 18)
{
    return sizeof(__typeof__(__PRETTY_FUNCTION__));
}
