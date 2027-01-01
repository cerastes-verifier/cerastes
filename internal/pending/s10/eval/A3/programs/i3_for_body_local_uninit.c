#include <cerastes.h>

int main(void)
{
  int s = 0;
  int i;
  CERASTES_INVARIANT(0 <= i && i <= 3 && 0 <= s && s <= i)
  CERASTES_DECREASES(3 - i)
  for (i = 0; i < 3; i = i + 1) {
    int x;
    int y;
    if (i == 0) {
      x = 1;
      y = 1;
    }
    if (i == 2) {
      y = 5;
      continue;
    }
    if (x == 1 && y == 1) {
      s = s + 1;
    }
  }
  return 0;
}
