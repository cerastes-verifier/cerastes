#define static_assert(...)
#include <cerastes.h>
int f() CERASTES_ENSURES(r, r == 1)
{
    return 1;
}
