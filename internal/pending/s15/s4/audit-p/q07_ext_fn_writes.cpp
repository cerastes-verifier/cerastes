#include <cerastes.h>
static int g = 5;
void bump() CERASTES_REQUIRES(cerastes_owns(g)) CERASTES_ENSURES(cerastes_owns(g)) { g = 99; }
int main() { CERASTES_CHECK(g == 5); return g - 5; }
