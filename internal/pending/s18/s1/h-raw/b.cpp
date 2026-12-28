#include <cerastes.h>
#include "hc.h"
#include "hz.h"
int use(void)
    CERASTES_ENSURES(r, r == 3)
{
    return cap();
}
