#include <cerastes.h>

int main(void)
{
  int i = 0;
  int j = 0;
  int *pj = &j;
  CERASTES_INVARIANT(0 <= i && i <= 3 && j == i)
  CERASTES_DECREASES(3 - i)
  while (i < 3 && (*pj = *pj + 1) < 10) {
    i = i + 1;
  }
  CERASTES_CHECK(i == 3 && j == 3);
  return 0;
}
// RIGHT: i == 3 && j == 3
// WRONG: i == 3 && j == 4
