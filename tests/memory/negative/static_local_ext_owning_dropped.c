// expect: error leak @ L25
// mode: c23, c++20
// twin: tests/memory/static_local_ext_owning_pointer.c
// Pins: record 0076 item 8: the block the `static` local holds after a declared-only function is dropped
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
  fire();
  cache = NULL;  // <- here
  return 0;
}
