// Audit LA-r2 scratch probe (not a test): tests/memory/heap_guard_invariant.c with one more function that allocates an int array
#include <cerastes.h>
#include <stddef.h>

void fill(int **pp, int n)
    CERASTES_REQUIRES(cerastes_owns(*pp) && (*pp == NULL || cerastes_owns(**pp)) && 0 <= n && n <= 100)
    CERASTES_ENSURES(cerastes_owns(*pp) && *pp == cerastes_old(*pp) && (*pp == NULL || cerastes_owns(**pp)))
{
  int *p0 = *pp;
  (void)(p0 == *pp);
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && *pp == p0 && (*pp == NULL || cerastes_owns(**pp)))
  CERASTES_DECREASES(n - i)
  while (i < n) {
    if (*pp != NULL) {
      **pp = i;
    }
    i += 1;
  }
}
#include <stdlib.h>
int g(int n) CERASTES_REQUIRES(0 <= n && n <= 100) CERASTES_ENSURES(r, r == 0) { int *p = (int *)malloc(n * sizeof(int)); free(p); return 0; }
