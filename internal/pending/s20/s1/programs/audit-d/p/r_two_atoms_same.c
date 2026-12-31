// right
#include <cerastes.h>
struct P { int x; int y; };

struct P ga[3];
void set(int c) CERASTES_REQUIRES(c == 1 ? cerastes_owns(ga) : cerastes_reads(ga)) CERASTES_ENSURES(c == 1 ? cerastes_owns(ga) : cerastes_reads(ga))
{
  int i = 1;
  int n0 = 0;
  CERASTES_INVARIANT(1 <= i && i <= 3 && 0 <= n0 && n0 <= 5)
  CERASTES_DECREASES(5 - n0)
  while (n0 < 5) { if (c == 1 && i < 3) { ga[i].x = 5; i++; } n0++; }
}
