#include <cerastes.h>
#include <stdlib.h>
int g = 1;
int h_global(void) CERASTES_REQUIRES(cerastes_owns(g) && g == 1) CERASTES_ENSURES(cerastes_owns(g)) { int *q = (int *)malloc(sizeof(int)); int i = 0; if (q == NULL) { return 0; } *q = 0; free(q);
  CERASTES_INVARIANT(0 <= i && i <= 3) CERASTES_INVARIANT(g == 0 || cerastes_owns_block(q)) CERASTES_DECREASES(3 - i)
  while (i < 3) { i = i + 1; }
  return 0; }
int h_twoload(void) { int one = 1; int *p = &one; int **pp = &p; int *q = (int *)malloc(sizeof(int)); int i = 0; if (q == NULL) { return 0; } *q = 0; free(q);
  CERASTES_INVARIANT(0 <= i && i <= 3) CERASTES_INVARIANT(**pp == 0 || cerastes_owns_block(q)) CERASTES_DECREASES(3 - i)
  while (i < 3) { i = i + 1; }
  return 0; }
int h_owns(int *a, int n) CERASTES_REQUIRES(n == 2 && cerastes_reads_range(a, n) && a[1] == 1) { int *q = (int *)malloc(sizeof(int)); int i = 0; if (q == NULL) { return 0; } *q = 0; free(q);
  CERASTES_INVARIANT(0 <= i && i <= 3) CERASTES_INVARIANT(a[1] == 0 || cerastes_owns(*q)) CERASTES_DECREASES(3 - i)
  while (i < 3) { i = i + 1; }
  return 0; }
int h_loop_writes(void) { int f = 0; int *pf = &f; int *q = (int *)malloc(sizeof(int)); int i = 0; if (q == NULL) { return 0; } *q = 0; free(q);
  CERASTES_INVARIANT(0 <= i && i <= 3) CERASTES_INVARIANT(*pf == 0 || cerastes_owns_block(q)) CERASTES_DECREASES(3 - i)
  while (i < 3) { *pf = 1; i = i + 1; }
  return 0; }
int h_loop_frees(void) { int f = 1; int *pf = &f; int *q = (int *)malloc(sizeof(int)); int i = 0; if (q == NULL) { return 0; } *q = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3) CERASTES_INVARIANT(*pf == 0 || cerastes_owns_block(q)) CERASTES_DECREASES(3 - i)
  while (i < 3) { if (i == 1) { free(q); } i = i + 1; }
  return 0; }
int main(void) { return 0; }
