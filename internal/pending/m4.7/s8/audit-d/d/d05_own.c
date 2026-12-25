#include <cerastes.h>
static int counter;
void next(void) CERASTES_REQUIRES(cerastes_owns(counter) && counter < 100) CERASTES_ENSURES(cerastes_owns(counter) && counter == cerastes_old(counter) + 1);
int main(void) { next(); CERASTES_CHECK(counter == 1); return counter; }
