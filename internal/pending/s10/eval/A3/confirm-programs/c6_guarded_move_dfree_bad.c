#include <cerastes.h>
#include <stdlib.h>
int main(void) {
  int *p = (int *)malloc(sizeof(int)); int *q = (int *)malloc(sizeof(int)); int i = 0;
  if (p == NULL || q == NULL) { free(p); free(q); return 0; }
  *p = 1; *q = 2;
  CERASTES_INVARIANT(0 <= i && i <= 1 && (i == 0 || p == q)) CERASTES_INVARIANT(cerastes_owns_block(p)) CERASTES_INVARIANT(i == 1 || cerastes_owns_block(q)) CERASTES_DECREASES(1 - i)
  while (i < 1) { free(q); q = p; i = i + 1; }
  free(p); free(q);
  return 0; }
