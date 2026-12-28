#include <cerastes.h>

unsigned long f()
    CERASTES_ENSURES(r, r == 18)
{
    static_assert(sizeof(__PRETTY_FUNCTION__) == 18, ""); return 18;
}
