// Audit LA-r2 scratch probe (not a test): tests/memory/atom_on_cell_pointer.c with one more function that allocates an int array
#include <cerastes.h>
#include <stdlib.h>

void walk(int n) CERASTES_REQUIRES(0 <= n)
{
  int x = 0;
  int *q = &x;
  int **qq = &q;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && cerastes_owns(*q))
  CERASTES_DECREASES(n - i)
  while (i < n) {
    **qq = i;
    i += 1;
  }
}
int g(int n) CERASTES_REQUIRES(0 <= n && n <= 100) CERASTES_ENSURES(r, r == 0) { int *p = (int *)malloc(n * sizeof(int)); free(p); return 0; }
