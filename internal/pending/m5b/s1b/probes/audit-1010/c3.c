#include <cerastes.h>
struct pt { int x; };
int g;
void touch(struct pt s);
int caller(void) CERASTES_REQUIRES(cerastes_owns(g)) CERASTES_ENSURES(cerastes_owns(g)) { struct pt a; a.x = 1; g = 1; touch(a); CERASTES_CHECK(g == 1); return a.x; }
