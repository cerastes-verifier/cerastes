#include <cerastes.h>
#include <stdlib.h>

int main(void)
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    int *p = (int *)malloc(sizeof(int));
    int j = 0;
    CERASTES_INVARIANT(0 <= j && j <= 2)
    CERASTES_DECREASES(2 - j)
    while (j < 2) {
      p = NULL;
      j = j + 1;
    }
    i = i + 1;
  }
  return 0;
}
