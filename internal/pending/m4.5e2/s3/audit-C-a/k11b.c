// audit C-a item 7: its negation (verifies if built: members are different blocks)
#include <cerastes.h>
#include <stddef.h>
int g[8]; int h[4]; struct G { int x; int y; } gs;
void k11(void) { CERASTES_CHECK(!(&gs.x < &gs.y)); }
