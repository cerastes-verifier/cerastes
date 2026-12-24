#include "pre.h"
#include "h_pos.h"
#define NEXT(v) ((v) + 1)
#define TWICE(v) \
  ((v) * 2)
#define SET(c, v) cell_any(c, (v) - 1)
#define ARG big + 3
struct pos { int v; };
void cell_any(struct cell *c, int v)
    CERASTES_REQUIRES(cell(c))
    CERASTES_ENSURES(cell(c))
{
  CERASTES_UNFOLD(cell(c));
  c->x = 0;
  CERASTES_FOLD(cell(c));
  (void)v;
}
int cell_get(struct cell *c, int v)
    CERASTES_REQUIRES(cell(c))
    CERASTES_ENSURES(r, cell(c))
{
  CERASTES_UNFOLD(cell(c));
  c->x = 0;
  CERASTES_FOLD(cell(c));
  return v;
}
int t(struct cell *c, int i, int big, struct pos *p, int *q)
    CERASTES_REQUIRES(cell(c))
    CERASTES_ENSURES(r, cell(c))
{
  cell_any(c,
           big + 1);
  cell_any(c, NEXT(big));
  cell_any(c, TWICE(big));
  cell_any(c, p->v);
  cell_any(c, 5 / i);
  cell_any(c, q[i]);
  cell_any(c, HDR_NEXT(big));
  cell_any(c, ARG);
  int r = cell_get(c, NEXT(big) - 2);
  r = cell_get(c, TWICE(r));
  return cell_get(c, HDR_NEXT(r));
}
