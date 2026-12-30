// right
#include <cerastes.h>
struct P { int x; int y; };
int main(void)
{
  static struct P v[4] = {{0, 2}, {0, 4}, {0, 6}, {0, 8}};
  int i = 1;
  v[0].x = 3;
  CERASTES_INVARIANT(1 <= i && i <= 4)
  CERASTES_DECREASES(4 - i)
  while (i < 4) { v[i].x = 7; i++; }
  CERASTES_CHECK(v[0].x == 3);
  return 0;
}
