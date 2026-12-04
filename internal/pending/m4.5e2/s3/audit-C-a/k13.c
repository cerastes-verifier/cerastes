// audit C-a item 7: two globals: an ordering (false: the check fails) and a difference (pointer-comparison)
#include <cerastes.h>
#include <stddef.h>
int g[8]; int h[4]; struct G { int x; int y; } gs;
void k13(void) { CERASTES_CHECK(g < h); }
void k14(void) { CERASTES_CHECK(h - g != 99); }
void k15(void) { CERASTES_CHECK(!(g < h) && !(h <= g)); }
