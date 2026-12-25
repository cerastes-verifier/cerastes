#include <cerastes.h>
static int counter;
void next(void) CERASTES_REQUIRES(cerastes_owns(counter) && counter < 100) CERASTES_ENSURES(cerastes_owns(counter) && counter == cerastes_old(counter) + 1) { ++counter; }
