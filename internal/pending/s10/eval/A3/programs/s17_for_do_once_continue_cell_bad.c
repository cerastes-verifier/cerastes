#include <cerastes.h>

int main(void)
{
  int i;
  int s = 0;
  int *ps = &s;
  CERASTES_INVARIANT(0 <= i && i <= 4 && s == i)
  CERASTES_DECREASES(4 - i)
  for (i = 0; i < 4; i++) {
    do {
      if (i % 2 == 0) {
        *ps = *ps + 1;
        continue;
      }
      *ps = *ps + 1;
    } while (0);
    switch (i) {
    case 1:
      continue;
    case 2:
      break;
    default:
      break;
    }
  }
  CERASTES_CHECK(s == 3 && i == 4);
  return 0;
}
// RIGHT: s == 4 && i == 4
// WRONG: s == 3 && i == 4
