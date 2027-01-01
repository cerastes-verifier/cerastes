#include <cerastes.h>
#include <stdlib.h>

void get(int **out)
    CERASTES_REQUIRES(cerastes_owns(*out) && *out == NULL)
    CERASTES_ENSURES(cerastes_owns(*out) && (*out == NULL || cerastes_owns_block(*out)))
{
  *out = (int *)malloc(sizeof(int));
}

int main(void)
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    int *q = NULL;
    get(&q);
    i = i + 1;
  }
  return 0;
}
