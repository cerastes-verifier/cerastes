#include <cerastes.h>
#include <stdlib.h>

int main(void)
{
  int *v[2] = {NULL, NULL};
  v[0] = (int *)malloc(sizeof(int));
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 2)
  CERASTES_DECREASES(2 - i)
  while (i < 2) {
    v[i] = NULL;
    i = i + 1;
  }
  return 0;
}
