// audit B probe: a callee steps the caller's owner through int **; the caller then returns or frees
#include <cerastes.h>
#include <stdlib.h>
#include <stddef.h>

void step(int **pp)
    CERASTES_REQUIRES(cerastes_owns(*pp) && *pp != NULL && cerastes_owns(**pp))
    CERASTES_ENSURES(cerastes_owns(*pp))
{
  (*pp)++;
}

void clear(int **pp)
    CERASTES_REQUIRES(cerastes_owns(*pp))
    CERASTES_ENSURES(cerastes_owns(*pp))
{
  *pp = NULL;
}

int c1_leak_after_step(void)
{
  CERASTES_OWNING int *p = (int *)malloc(sizeof(int));
  if (p == NULL) {
    return -1;
  }
  *p = 1;
  step(&p);
  return 0;
}

int c2_free_after_step(void)
{
  CERASTES_OWNING int *p = (int *)malloc(sizeof(int));
  if (p == NULL) {
    return -1;
  }
  *p = 1;
  step(&p);
  free(p);
  return 0;
}

int c3_clear_leak(void)
{
  CERASTES_OWNING int *p = (int *)malloc(sizeof(int));
  if (p == NULL) {
    return -1;
  }
  clear(&p);
  return 0;
}
