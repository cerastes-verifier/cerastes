#include <cerastes.h>
#include <stddef.h>
static int *gp;
void bump(void)
    CERASTES_REQUIRES(cerastes_owns(gp) && gp != NULL && cerastes_owns(*gp))
    CERASTES_ENSURES(cerastes_owns(gp) && cerastes_owns(*gp) && *gp == 1);
