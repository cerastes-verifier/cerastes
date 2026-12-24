#include "pre.h"
int g(void);
int gg;
void t(struct cell *c, int i)
    CERASTES_REQUIRES(cell(c) && 0 <= i && i < 10)
    CERASTES_ENSURES(cell(c))
{
  cell_set(c, i + (0 && (gg = 4)));
  cell_set(c, i + (int)sizeof(g()));
  cell_set(c, i + (1 ? 2 : g()));
  cell_set(c, i + (1 || i++));
  cell_set(c, i + (int)sizeof(i++));
  cell_set(c, (i, 2) + 1);
}
