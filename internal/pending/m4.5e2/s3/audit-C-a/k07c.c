// audit C-a item 7: the later-conjunct spelling of k07a (C23 folds it)
#include <cerastes.h>
#include <stddef.h>
int g[8]; int h[4]; struct G { int x; int y; } gs;
void k07(int i) CERASTES_REQUIRES(0 <= i) { CERASTES_CHECK(0 <= i && &g[1] < &g[2]); }
