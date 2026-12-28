#include <cerastes.h>

unsigned long f()
    CERASTES_ENSURES(r, r == 18)
{
    const int L = sizeof(__PRETTY_FUNCTION__); return L;
}
