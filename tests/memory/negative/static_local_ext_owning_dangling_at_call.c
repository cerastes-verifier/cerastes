// expect: error permission @ L25
// mode: c23, c++20
// twin: tests/memory/static_local_ext_owning_pointer.c
// Pins: record 0076 item 8: the `owning` local still holds the freed pointer when a declared-only function is called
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
  free(cache);
  fire();  // <- here
  if (cache != NULL)
  {
    *cache = 2;
  }
  return 0;
}
