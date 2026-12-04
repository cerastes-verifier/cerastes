// audit C-a item 7: the wrong twin of k07a: must not verify
#include <cerastes.h>
#include <stddef.h>
int g[8]; int h[4]; struct G { int x; int y; } gs;
void k07(void) { CERASTES_CHECK(&g[2] < &g[1]); }
