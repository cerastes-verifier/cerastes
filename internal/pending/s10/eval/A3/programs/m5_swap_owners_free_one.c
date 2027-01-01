#include <cerastes.h>
#include <stdlib.h>

int main(void)
{
  int *p CERASTES_OWNING = (int *)malloc(sizeof(int));
  int *q CERASTES_OWNING = NULL;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    q = p;
    p = NULL;
    i = i + 1;
  }
  free(p);
  return 0;
}
