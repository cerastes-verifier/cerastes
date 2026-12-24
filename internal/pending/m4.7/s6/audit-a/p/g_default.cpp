#include "pre.h"
void cell_any(struct cell *c, int v)
    CERASTES_REQUIRES(cell(c))
    CERASTES_ENSURES(cell(c))
{
  CERASTES_UNFOLD(cell(c));
  c->x = 0;
  CERASTES_FOLD(cell(c));
  (void)v;
}
void cell_def(struct cell *c, int big, int v = 2147483647 - 5 + 0, int w = -1)
    CERASTES_REQUIRES(cell(c))
    CERASTES_ENSURES(cell(c))
{
  CERASTES_UNFOLD(cell(c));
  c->x = 0;
  CERASTES_FOLD(cell(c));
  (void)v;
  (void)big;
  (void)w;
}
int gbig = 7;
void cell_defg(struct cell *c, int v = gbig + 1)
    CERASTES_REQUIRES(cell(c))
    CERASTES_ENSURES(cell(c))
{
  CERASTES_UNFOLD(cell(c));
  c->x = 0;
  CERASTES_FOLD(cell(c));
  (void)v;
}
void t(struct cell *c, int big)
    CERASTES_REQUIRES(cell(c))
    CERASTES_ENSURES(cell(c))
{
  cell_def(c, big);
  cell_defg(c);
}
