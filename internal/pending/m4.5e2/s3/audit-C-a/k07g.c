// audit C-a item 7: g + 1 < g + 2 alone in a check
#include <cerastes.h>
#include <stddef.h>
int g[8]; int h[4]; struct G { int x; int y; } gs;
void k07(void) { CERASTES_CHECK(g + 1 < g + 2); }
