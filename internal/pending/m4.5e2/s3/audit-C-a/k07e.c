// audit C-a item 7: in a loop invariant
#include <cerastes.h>
#include <stddef.h>
int g[8]; int h[4]; struct G { int x; int y; } gs;
void k07(int n) CERASTES_REQUIRES(0 <= n) { int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && &g[1] < &g[2])
  CERASTES_DECREASES(n - i)
  while (i < n) { i++; } }
