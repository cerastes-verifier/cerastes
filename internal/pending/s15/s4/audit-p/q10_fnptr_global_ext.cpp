#include <cerastes.h>
static int g = 5;
static void bump() CERASTES_REQUIRES(cerastes_owns(g)) CERASTES_ENSURES(cerastes_owns(g)) { g = 99; }
void (*hook)() = bump;
int main() { CERASTES_CHECK(g == 5); return g - 5; }
