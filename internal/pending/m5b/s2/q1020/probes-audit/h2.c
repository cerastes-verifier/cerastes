#define _Static_assert(...)
#include <cerastes.h>
int f(void) CERASTES_ENSURES(r, r == 1)
{
    return 1;
}
