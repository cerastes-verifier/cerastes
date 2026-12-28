#include <cerastes.h>
static int g = 5;
static void bump() CERASTES_REQUIRES(cerastes_owns(g)) CERASTES_ENSURES(cerastes_owns(g)) { g = 99; }
struct H { void (*cb)(); int n; };
static const H ch = {bump, 1};
const H *gh = &ch;
int main() { CERASTES_CHECK(g == 5); return g - 5; }
