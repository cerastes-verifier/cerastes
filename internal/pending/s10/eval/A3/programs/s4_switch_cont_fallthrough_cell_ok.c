#include <cerastes.h>

int main(void)
{
  int i = 0;
  int a = 0;
  int b = 0;
  int *pa = &a;
  CERASTES_INVARIANT(0 <= i && i <= 4)
  CERASTES_INVARIANT((i == 0 && a == 0 && b == 0) || (i == 1 && a == 1 && b == 1) || (i == 2 && a == 1 && b == 2) || (i == 3 && a == 1 && b == 2) || (i == 4 && a == 11 && b == 12))
  CERASTES_DECREASES(4 - i)
  while (i < 4) {
    switch (i) {
    case 0:
      *pa = *pa + 1;
    case 1:
      b = b + 1;
      break;
    case 2:
      i = i + 1;
      continue;
    default:
      *pa = *pa + 10;
      b = b + 10;
      break;
    }
    i = i + 1;
  }
  CERASTES_CHECK(a == 11 && b == 12);
  return 0;
}
// RIGHT: a == 11 && b == 12
// WRONG: a == 11 && b == 13
