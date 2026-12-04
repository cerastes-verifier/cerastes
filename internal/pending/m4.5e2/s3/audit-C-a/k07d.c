// audit C-a item 7: out of the array: must not verify
#include <cerastes.h>
#include <stddef.h>
int g[8]; int h[4]; struct G { int x; int y; } gs;
void k07(void) { CERASTES_CHECK(&g[1] < &g[9]); }
