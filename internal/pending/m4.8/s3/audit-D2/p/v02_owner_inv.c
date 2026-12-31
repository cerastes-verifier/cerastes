#include <cerastes.h>
#include <stdlib.h>
int f(int n) CERASTES_REQUIRES(0 <= n && n <= 9)
{
  int *v CERASTES_OWNING = (int *)calloc(1, sizeof(int));
  if (v == NULL) { return 0; }
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && v != NULL && cerastes_owns(*v))
  CERASTES_DECREASES(n - i)
  while (i < n) { free(v); v = (int *)calloc(1, sizeof(int)); if (v == NULL) { return 0; } i = i + 1; }
  free(v);
  return 1;
}
