#include <cerastes.h>
struct H { int *p; int k; };
void set9(int *q) CERASTES_REQUIRES(cerastes_owns(*q)) CERASTES_ENSURES(cerastes_owns(*q)) { *q = 9; }
int main(void) { int x = 5; int y = 6; struct H h = {&x, 0}; struct H *ph = &h; int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3) CERASTES_DECREASES(3 - i)
  while (i < 3) { ph->p = i == 1 ? &x : &y; i = i + 1; }
  set9(h.p);
  return 0; }
