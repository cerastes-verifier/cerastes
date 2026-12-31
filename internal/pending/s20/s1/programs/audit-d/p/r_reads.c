// right
#include <cerastes.h>
struct P { int x; int y; };

struct P ga[3];
int get(void) CERASTES_REQUIRES(cerastes_reads(ga)) CERASTES_ENSURES(cerastes_reads(ga))
{
  int i = 1;
  int s = 0;
  CERASTES_INVARIANT(1 <= i && i <= 3 && 0 <= s && s <= 2)
  CERASTES_DECREASES(3 - i)
  while (i < 3) { if (ga[i].x == 1) { if (s < 2) { s++; } } i++; }
  return s;
}
