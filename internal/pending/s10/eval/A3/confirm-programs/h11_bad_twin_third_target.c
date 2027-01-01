#include <cerastes.h>
void set(int **h) CERASTES_REQUIRES(cerastes_owns(*h) && cerastes_owns(**h)) CERASTES_ENSURES(cerastes_owns(*h) && cerastes_owns(**h) && *h == cerastes_old(*h)) { **h = 9; }
int main(void) { int x = 5; int y = 6; int *p = &x; int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3 && (p == &x || p == &y)) CERASTES_DECREASES(3 - i)
  while (i < 3) { set(&p); p = &y; i = i + 1; }
  CERASTES_CHECK(x == 5 && y == 6);
  return 0; }
