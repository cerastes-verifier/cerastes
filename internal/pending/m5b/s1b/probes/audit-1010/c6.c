#include <cerastes.h>
struct pt { int x; };
int g;
void sink(int *p CERASTES_OWNING, struct pt *q);
int caller(int *p CERASTES_OWNING) CERASTES_REQUIRES(cerastes_owns(g)) CERASTES_ENSURES(cerastes_owns(g)) { struct pt a; a.x = 1; g = 1; sink(p, &a); CERASTES_CHECK(a.x == 1 && g == 1); return a.x; }
