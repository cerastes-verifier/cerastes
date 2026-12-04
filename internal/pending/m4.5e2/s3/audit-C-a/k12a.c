// audit C-a item 7: element addresses of two globals compared for identity
#include <cerastes.h>
#include <stddef.h>
int g[8]; int h[4]; struct G { int x; int y; } gs;
void k12(void) { CERASTES_CHECK(&g[1] != &h[1]); }
