#include "pre.h"
struct pos { int v; };
int t(struct cell *c, int i, struct pos *p)
    CERASTES_REQUIRES(cell(c) && 0 <= i && i < 10)
    CERASTES_ENSURES(r, cell(c))
{
  int x = 0;
  int z = cell_put(c, z + 1);
  x = (x++, cell_put(c, x + 1));
  x = (cell_set(c, i + 1), 3);
  x += cell_put(c, i + 1);
  p->v = cell_put(c, i + 1);
  x = cell_put(c, i + 1) + 1;
  x = cell_put(c, cell_put(c, i + 1) + 1);
  x = i ? cell_put(c, i + 1) : 2;
  if (cell_put(c, i + 1)) { x = 2; }
  CERASTES_CHECK(cell_put(c, i + 1) == 2);
  cell_set(c, i + 1), x++;
  (void)cell_put(c, i + 1);
  int w = cell_put(c, i + 1), *pw = &w;
  for (x = 0; x < 3; x = cell_put(c, x + 1)) { }
  return z + *pw;
}
