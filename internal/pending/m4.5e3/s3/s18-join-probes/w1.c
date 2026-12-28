#include "mk.h"
// wrong programs, one fault per function; each must be refused where marked
int vac(int have, struct P *p, int m)
    CERASTES_REQUIRES(cerastes_owns_range(p, m) && 0 <= m)
    CERASTES_ENSURES(r, cerastes_owns_range(p, m))
{
  MAKE;
  int v = have && n->next->value > 0;
  STEP;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= m && cerastes_forall(x_zero, p, i))
  CERASTES_DECREASES(m - i)
  while (i < m) {
    p[i].x = 0;
    i = i + 1;
  }
  v = have && n->next->value > 0;
  STEP;
  if (have) {
    CERASTES_CHECK(v == 0); // W1 wrong: 1
  } else {
    CERASTES_CHECK(v == 1); // W2 wrong: 0
  }
  DROP;
  return v;
}
int inv_wrong(int have, struct P *p, int m)
    CERASTES_REQUIRES(cerastes_owns_range(p, m) && 0 <= m)
    CERASTES_ENSURES(r, cerastes_owns_range(p, m))
{
  MAKE;
  int v = have && n->next->value > 0;
  STEP;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= m && cerastes_forall(x_zero, p, i))
  CERASTES_DECREASES(m - i)
  while (i < m) {
    p[i].x = i; // W3 not kept
    i = i + 1;
  }
  DROP;
  return v;
}
int unflagged(int have, struct P *p, int m)
    CERASTES_REQUIRES(cerastes_owns_range(p, m) && 0 <= m && cerastes_forall(x_zero, p, m))
    CERASTES_ENSURES(r, cerastes_owns_range(p, m))
{
  MAKE;
  CERASTES_CHECK((!have || n->next->value == 5) && cerastes_forall(x_zero, p, m));
  STEP;
  CERASTES_CHECK((have || n->next->value == 5) && cerastes_forall(x_zero, p, m)); // W4 the link is unset where the flag is false
  DROP;
  return 0;
}
int past(int have, struct P *p, int m)
    CERASTES_REQUIRES(cerastes_owns_range(p, m) && 0 <= m && m < 1000 && cerastes_forall(x_zero, p, m))
    CERASTES_ENSURES(r, cerastes_owns_range(p, m))
{
  MAKE;
  CERASTES_CHECK((!have || n->next->value == 5) && cerastes_forall(x_zero, p, m + 1)); // W5 past the range
  STEP;
  DROP;
  return 0;
}
