#include <cerastes.h>
#include <stddef.h>
struct P { int x; int y; };
struct P g[3];
int main(void)
{
  g[1].y = 5;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    g[i].x = i;
    i = i + 1;
  }
  CERASTES_CHECK(g[1].y == 5);
  return 0;
}
