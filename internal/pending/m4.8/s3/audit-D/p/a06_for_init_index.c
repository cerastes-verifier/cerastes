#include <cerastes.h>
struct e { int key; int value; };
int f(void) CERASTES_ENSURES(r, r == 100)
{
  struct e t[4] = {{0, 0}, {0, 0}, {0, 0}, {0, 0}};
  t[0].key = 100;
  CERASTES_DECREASES(4 - i)
  for (int i = 1; i < 4; ++i) CERASTES_INVARIANT(1 <= i && i <= 4) { t[i].key = i; }
  return t[0].key;
}
