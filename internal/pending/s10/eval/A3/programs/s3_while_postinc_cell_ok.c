#include <cerastes.h>

int main(void)
{
  int i = 0;
  int n = 0;
  int *pi = &i;
  CERASTES_INVARIANT(0 <= i && i <= 3 && n == i)
  CERASTES_DECREASES(4 - i)
  while ((*pi)++ < 3) {
    n = n + 1;
    if (n == 2) {
      continue;
    }
  }
  CERASTES_CHECK(n == 3 && i == 4);
  return 0;
}
// RIGHT: n == 3 && i == 4
// WRONG: n == 3 && i == 3
