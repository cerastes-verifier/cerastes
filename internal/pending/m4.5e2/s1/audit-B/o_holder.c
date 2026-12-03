// audit B probe: a NON-owning local holds the malloc result, is stepped, and is then handed on
#include <cerastes.h>
#include <stdlib.h>
#include <stddef.h>

void take(int *p)
    CERASTES_REQUIRES(p == NULL || cerastes_owns_block(p));

CERASTES_OWNING int *h1_return_owning(void)
{
  int *q = (int *)malloc(sizeof(int));
  if (q == NULL) {
    return NULL;
  }
  q++;
  return q;
}

int h2_free(void)
{
  int *q = (int *)malloc(sizeof(int));
  if (q == NULL) {
    return -1;
  }
  q++;
  free(q);
  return 0;
}

int h3_into_owner(void)
{
  int *q = (int *)malloc(sizeof(int));
  if (q == NULL) {
    return -1;
  }
  q++;
  CERASTES_OWNING int *o = q;
  (void)o;
  return 0;
}

int h4_call_take(void)
{
  int *q = (int *)malloc(sizeof(int));
  if (q == NULL) {
    return -1;
  }
  q++;
  take(q);
  return 0;
}

int *h5_return_ensures_block(void)
    CERASTES_ENSURES(r, r == NULL || cerastes_owns_block(r))
{
  int *q = (int *)malloc(sizeof(int));
  if (q == NULL) {
    return NULL;
  }
  q += 1;
  return q;
}

int h6_step_back_free_ok(void)
{
  int *q = (int *)malloc(sizeof(int));
  if (q == NULL) {
    return -1;
  }
  q++;
  q--;
  free(q);
  return 0;
}
