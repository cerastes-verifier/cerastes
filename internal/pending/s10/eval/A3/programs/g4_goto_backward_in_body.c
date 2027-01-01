#include <cerastes.h>

int main(void)
{
  int i = 0;
  int k = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
  top:
    k = 0;
    if (k == 0) {
      goto top;
    }
    i = i + 1;
  }
  return 0;
}
