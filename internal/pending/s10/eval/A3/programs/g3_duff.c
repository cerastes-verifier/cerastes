#include <cerastes.h>

int main(void)
{
  int i = 10;
  int a[4] = {0, 0, 0, 0};
  switch (i) {
  case 10:
    CERASTES_INVARIANT(0 <= i && i < 4)
    CERASTES_DECREASES(4 - i)
    while (i < 3) {
    default:
      a[i] = 1;
      i = i + 1;
    }
  }
  return 0;
}
