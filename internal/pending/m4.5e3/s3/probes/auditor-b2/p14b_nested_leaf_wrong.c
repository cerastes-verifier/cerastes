#include <cerastes.h>
struct N { int a; int b; };
struct O { struct N n; int z; };
struct O go[2];
CERASTES_PURE bool b_zero(int k, const struct O *p, int m) { return !(0 <= k && k < m) || p[k].n.b == 0; }
int g(void) CERASTES_REQUIRES(cerastes_owns(go)) CERASTES_ENSURES(r, cerastes_owns(go) && r == 0)
{ int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 2 && cerastes_forall(b_zero, go, i))
  CERASTES_DECREASES(2 - i)
  while (i < 2) { go[i].n.a = 0; go[i].z = 0; i = i + 1; }
  return go[1].n.b; }
