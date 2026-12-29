#include <cerastes.h>
#include <limits.h>
#include "inc/uh.h"
int main(void)
    CERASTES_ENSURES(r, r == 1)
{
    return UCAT(SHRT_MAX, 0) == 327670;
}
