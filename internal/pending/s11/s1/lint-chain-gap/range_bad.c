// Audit LA-r scratch probe (not a test): the pointer local is the heap array (the function holds the token), and the invariant says *r == 0 of a cell that holds 1: invariant-entry
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>
int f(int n) CERASTES_REQUIRES(1 <= n && n <= 100) {
  int *p = (int *)malloc(n * sizeof(int));
  if (p == NULL) { return -1; }
  p[0] = 1;
  int *r = p;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n)
  CERASTES_INVARIANT(*r == 0)
  CERASTES_DECREASES(n - i)
  while (i < n) { i++; }
  free(p);
  return 0;
}
