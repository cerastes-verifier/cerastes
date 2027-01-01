#include <cerastes.h>
#include <stdlib.h>
int main(void) { int a[3] = {0, 0, 0}; int *q = (int *)malloc(sizeof(int)); int i = 0; if (q == NULL) { return 0; } *q = 0; free(q);
  CERASTES_INVARIANT(0 <= i && i <= 3) CERASTES_INVARIANT((i == 3 || a[i] == 0) || cerastes_owns_block(q)) CERASTES_DECREASES(3 - i)
  while (i < 3) { i = i + 1; }
  return 0; }
