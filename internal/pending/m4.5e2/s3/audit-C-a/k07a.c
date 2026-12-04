// audit C-a item 7: check(&g[1] < &g[2]) alone (record: an integer constant folded from addresses stays refused)
#include <cerastes.h>
#include <stddef.h>
int g[8]; int h[4]; struct G { int x; int y; } gs;
void k07(void) { CERASTES_CHECK(&g[1] < &g[2]); }
