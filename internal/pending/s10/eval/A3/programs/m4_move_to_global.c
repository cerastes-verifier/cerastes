#include <cerastes.h>
#include <stdlib.h>

int *g;

int main(void)
{
  int *p CERASTES_OWNING = (int *)malloc(sizeof(int));
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    if (p != NULL) {
      g = p;
      p = NULL;
    }
    i = i + 1;
  }
  return 0;
}
