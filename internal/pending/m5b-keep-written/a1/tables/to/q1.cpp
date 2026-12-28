#include <cerastes.h>

unsigned long f()
    CERASTES_ENSURES(r, r == 18)
{
    char a[sizeof __PRETTY_FUNCTION__] = {}; return sizeof(a);
}
