#include "h.h"
int gi[2];
CERASTES_PURE bool zero(int k, const int *p, int m) { return !(0 <= k && k < m) || p[k] == 0; }
int main(void)
{ CERASTES_CHECK(gi[1] == 0);
  CERASTES_CHECK(cerastes_forall(zero, gi, 2));
  return 0; }
