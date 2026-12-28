#include <cerastes.h>
#include <stddef.h>
#include "inc/uh.h"
int main(void)
    CERASTES_ENSURES(r, r == 1)
{
#if UHAS
    return 2;
#else
    return 1;
#endif
}
