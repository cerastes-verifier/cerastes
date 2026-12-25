#include <cerastes.h>
#include <stddef.h>

static int counter;

void bump(void)
    CERASTES_REQUIRES(cerastes_owns(counter) && counter < 100)  // <- here
    CERASTES_ENSURES(cerastes_owns(counter) && counter == cerastes_old(counter) + 1);  // <- here
