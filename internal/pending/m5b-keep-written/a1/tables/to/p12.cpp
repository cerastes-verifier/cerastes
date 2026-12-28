#include <cerastes.h>

unsigned long f()
    CERASTES_ENSURES(r, r == 18)
{
    __typeof__(__PRETTY_FUNCTION__) *p = nullptr; return sizeof(*p);
}
