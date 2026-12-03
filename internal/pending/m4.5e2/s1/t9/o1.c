#include <cerastes.h>
#include <stdlib.h>

int loop_owner(int n)
    CERASTES_REQUIRES(0 <= n && n < 3)
    CERASTES_ENSURES(r, r == 0 || r == -1)
{
  CERASTES_OWNING int *p = (int *)malloc(sizeof(int));
  if (p == NULL) {
    return -1;
  }
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n)
  CERASTES_DECREASES(n - i)
  while (i < n) {
    *p = i;
    i += 1;
  }
  free(p);
  return 0;
}

int loop_owner_reassign(int n)
    CERASTES_REQUIRES(0 <= n && n < 3)
    CERASTES_ENSURES(r, r == 0 || r == -1)
{
  CERASTES_OWNING int *p = (int *)malloc(sizeof(int));
  if (p == NULL) {
    return -1;
  }
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n)
  CERASTES_DECREASES(n - i)
  while (i < n) {
    p = NULL;
    i += 1;
  }
  free(p);
  return 0;
}
