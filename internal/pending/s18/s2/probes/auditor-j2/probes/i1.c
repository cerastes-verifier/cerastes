#include "mk.h"
// an ordinary loop whose invariant reads the chain under the flag beside the quantified member read; a read under the flag in front opens the chain where the flag is set
int right(int have, struct P *p, int m)
    CERASTES_REQUIRES(cerastes_owns_range(p, m) && 0 <= m)
    CERASTES_ENSURES(r, cerastes_owns_range(p, m) && cerastes_forall(x_zero, p, m))
{
  MAKE;
  STEP;
  int v = have && n->next->value == 5;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= m && cerastes_forall(x_zero, p, i) && (!have || n->next->value == 5))
  CERASTES_DECREASES(m - i)
  while (i < m) {
    p[i].x = 0;
    i = i + 1;
  }
  DROP;
  return v;
}
int wrong(int have, struct P *p, int m)
    CERASTES_REQUIRES(cerastes_owns_range(p, m) && 0 <= m)
    CERASTES_ENSURES(r, cerastes_owns_range(p, m) && cerastes_forall(x_zero, p, m))
{
  MAKE;
  STEP;
  int v = have && n->next->value == 5;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= m && cerastes_forall(x_zero, p, i) && (!have || n->next->value == 6)) // I1 wrong
  CERASTES_DECREASES(m - i)
  while (i < m) {
    p[i].x = 0;
    i = i + 1;
  }
  DROP;
  return v;
}
int flag_written(int have, struct P *p, int m)
    CERASTES_REQUIRES(cerastes_owns_range(p, m) && 0 <= m)
    CERASTES_ENSURES(r, cerastes_owns_range(p, m) && cerastes_forall(x_zero, p, m))
{
  MAKE;
  STEP;
  int g = have;
  int v = g && n->next->value == 5;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= m && cerastes_forall(x_zero, p, i) && (!g || n->next->value == 5)) // I2 the loop sets g where the link is unset
  CERASTES_DECREASES(m - i)
  while (i < m) {
    p[i].x = 0;
    g = 1;
    i = i + 1;
  }
  DROP;
  return v;
}
