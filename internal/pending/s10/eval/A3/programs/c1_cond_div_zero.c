#include <cerastes.h>

int main(void)
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3 && 10 / (2 - i) != 100) {
    i = i + 1;
  }
  return 0;
}
