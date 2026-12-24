#include "pre.h"
struct pos { int v; };
int t(struct cell *c, int i, struct pos *p)
    CERASTES_REQUIRES(cell(c) && 0 <= i && i < 10)
    CERASTES_ENSURES(r, cell(c))
{
  int x = 0;
  switch (i) {
  case 0:
    cell_set(c, i + 1);
    break;
  case 1:
    x = cell_put(c, x + i);
  case 2:
    cell_set(c, x - 1);
    break;
  default:
    break;
  }
  if (i > 3)
    cell_set(c, i - 3);
  else
    x = cell_put(c, i + 3);
  if (i == 5)
    goto out;
  cell_set(c, i + 5);
  cell_set(c, x + 0 * i);
  x = cell_put(c, x / 2);
  if (x > 100)
    goto out;
  CERASTES_INVARIANT(cell(c))
  CERASTES_DECREASES(20 - x)
  for (x = cell_put(c, i + 7); x < 20; x++) {
    cell_set(c, x * 2);
    if (x == 13)
      return cell_put(c, x - 13);
    if (x == 14)
      continue;
    if (x == 15)
      break;
  }
  CERASTES_INVARIANT(cell(c))
  CERASTES_DECREASES(x)
  while (x > 0)
    x = cell_put(c, x - 1);
  do
    cell_set(c, x + 1);
  while (0);
out:
  return cell_put(c, x * 0 + 1);
}
