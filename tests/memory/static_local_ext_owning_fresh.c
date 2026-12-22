// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0076 item 8: a declared-only function whose written `ensures` hands over a fresh block beside the implicit clause of an `owning` `static` local
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

int* make(void)
    CERASTES_ENSURES(r, r == NULL || cerastes_owns_block(r));

int next(void)
{
  CERASTES_OWNING static int* cache = NULL;
  if (cache == NULL)
  {
    cache = (int*)malloc(sizeof(int));
    if (cache == NULL)
    {
      return -1;
    }
  }
  *cache = 1;
  int* p = make();
  if (p != NULL)
  {
    *p = 2;
    free(p);
  }
  if (cache != NULL)
  {
    *cache = 3;
  }
  return 0;
}
