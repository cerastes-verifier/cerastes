#include <cerastes.h>

int main(void)
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 2)
  CERASTES_DECREASES(3 - i)
  do {
    if (i == 1) {
      i = i + 1;
      continue;
    }
    i = i + 1;
  } while (i < 3 && 10 / (2 - i) != 100);
  return 0;
}
