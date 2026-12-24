#include "pre.h"
struct pos { int v; };
int t(struct cell *c, int i, struct pos *p)
    CERASTES_REQUIRES(cell(c) && 0 <= i && i < 10)
    CERASTES_ENSURES(r, cell(c))
{
  int x = 0;
  int a1 = i + 1;
  int a = cell_put(c, a1);
  int a2 = a + 1;
  int b = cell_put(c, a2);
  { int a3 = x + p->v; x = cell_put(c, a3); }
  { int a4 = x + p->v + a + b; x = cell_put(c, a4); }
  { int a5 = x - p->v; return cell_put(c, a5); }
}
