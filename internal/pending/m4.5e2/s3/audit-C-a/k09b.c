// audit C-a item 7: the wrong twin of k09a: must not verify
#include <cerastes.h>
#include <stddef.h>
int g[8]; int h[4]; struct G { int x; int y; } gs;
void k09(void) { CERASTES_CHECK(&g[3] - g == 4); }
