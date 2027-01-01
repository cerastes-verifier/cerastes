#include <cerastes.h>
int main(void) { int x = 5; int y = 0; int *p = &x; int *r = &y; int i = 0; int j = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3) CERASTES_DECREASES(3 - i)
  while (i < 3) { *r = 9; i = i + 1; }
  CERASTES_CHECK(*p == 5 || y == 9);
  CERASTES_INVARIANT(0 <= j && j <= 3) CERASTES_DECREASES(3 - j)
  while (j < 3) { j = j + 1; }
  CERASTES_CHECK(y != 1 || x != 6 || *p == 6);
  return 0; }
