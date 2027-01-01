#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

int *g CERASTES_OWNING;

int main(void)
{
  g = (int *)malloc(sizeof(int));
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    g = NULL;
    i++;
  }
  return 0;
}
