#include <cerastes.h>

int main(void)
{
  int i = 0;
  int n = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    int j = 0;
    CERASTES_INVARIANT(0 <= j && j <= 3)
    CERASTES_DECREASES(3 - j)
    while (j < 3) {
      if (j == 1) {
        goto next;
      }
      j = j + 1;
    }
    n = n + 1;
  next:
    i = i + 1;
  }
  CERASTES_CHECK(n == 3);
  return 0;
}
