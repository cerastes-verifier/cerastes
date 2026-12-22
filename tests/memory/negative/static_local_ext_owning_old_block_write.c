// expect: error permission @ L26
// mode: c23, c++20
// twin: tests/memory/static_local_ext_owning_pointer.c
// Pins: record 0076 item 8: a write into the block held before a declared-only function, which may have freed it
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

void fire(void)
    CERASTES_ENSURES(true);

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
  int* t = cache;
  fire();
  *t = 3;  // <- here
  if (cache != NULL)
  {
    *cache = 2;
  }
  return 0;
}
