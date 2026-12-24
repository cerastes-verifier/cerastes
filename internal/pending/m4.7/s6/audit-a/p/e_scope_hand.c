#include "pre.h"
struct pos { int v; };
int t(struct cell *c, int i, struct pos *p)
    CERASTES_REQUIRES(cell(c) && 0 <= i && i < 10)
    CERASTES_ENSURES(r, cell(c))
{
  int x = 0;
  switch (i) {
  case 0:
    { int a = i + 1; cell_set(c, a); }
    break;
  case 1:
    { int a = x + i; x = cell_put(c, a); }
  case 2:
    { int a = x - 1; cell_set(c, a); }
    break;
  default:
    break;
  }
  if (i > 3)
    { int a = i - 3; cell_set(c, a); }
  else
    { int a = i + 3; x = cell_put(c, a); }
  if (i == 5)
    goto out;
  { int a = i + 5; cell_set(c, a); }
  { int a = x + 0 * i; cell_set(c, a); }
  { int a = x / 2; x = cell_put(c, a); }
  if (x > 100)
    goto out;
  { int a = i + 7; x = cell_put(c, a); }
  CERASTES_INVARIANT(cell(c))
  CERASTES_DECREASES(20 - x)
  for (; x < 20; x++) {
    { int a = x * 2; cell_set(c, a); }
    if (x == 13)
      { int a = x - 13; return cell_put(c, a); }
    if (x == 14)
      continue;
    if (x == 15)
      break;
  }
  CERASTES_INVARIANT(cell(c))
  CERASTES_DECREASES(x)
  while (x > 0)
    { int a = x - 1; x = cell_put(c, a); }
  do
    { int a = x + 1; cell_set(c, a); }
  while (0);
out:
  { int a = x * 0 + 1; return cell_put(c, a); }
}
