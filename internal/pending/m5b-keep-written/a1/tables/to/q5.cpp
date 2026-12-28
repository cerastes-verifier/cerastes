#include <cerastes.h>

unsigned long f()
    CERASTES_ENSURES(r, r == 18)
{
    return sizeof(char[sizeof __PRETTY_FUNCTION__]);
}
