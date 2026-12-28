#include "h.h"
struct N { struct N *next; int v; };
CERASTES_PURE bool next_any(int k, const struct N *p, int m) { return !(0 <= k && k < m) || p[k].next == NULL || p[k].next != NULL; }
int g(void) CERASTES_ENSURES(r, r == 0)
{ struct N v[2];
  v[0].next = NULL; v[0].v = 0; v[1].v = 0;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 2 && cerastes_forall(next_any, v, 2))
  CERASTES_DECREASES(2 - i)
  while (i < 2) { i = i + 1; }
  return v[0].v; }
