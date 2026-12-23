// expect: error leak @ L34
// mode: c23, c++20
// twin: tests/memory/static_local_ext_owning_fresh.c
// Pins: record 0076 item 8: the fresh block is the caller's own, not the `static` local's: dropped, it leaks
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
  }
  if (cache != NULL)
  {
    *cache = 3;
  }
  return 0;
}  // <- here
