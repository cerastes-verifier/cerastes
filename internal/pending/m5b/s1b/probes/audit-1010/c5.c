#include <cerastes.h>
struct pt { int x; };
int g;
struct pt mk(void);
int caller(void) CERASTES_REQUIRES(cerastes_owns(g)) CERASTES_ENSURES(cerastes_owns(g)) { g = 1; struct pt a = mk(); CERASTES_CHECK(g == 1); return a.x; }
