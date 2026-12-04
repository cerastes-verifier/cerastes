// audit C-a item 7: in a contract: a global base (must be rejected)
#include <cerastes.h>
#include <stddef.h>
int g[8]; int h[4]; struct G { int x; int y; } gs;
void k07(int i) CERASTES_REQUIRES(&g[1] < &g[2]) { (void)i; }
