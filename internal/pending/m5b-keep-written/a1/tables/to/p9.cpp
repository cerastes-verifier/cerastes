#include <cerastes.h>

unsigned long f()
    CERASTES_ENSURES(r, r == 18)
{
    const __typeof__(__PRETTY_FUNCTION__) &q = __PRETTY_FUNCTION__; return sizeof(q);
}
