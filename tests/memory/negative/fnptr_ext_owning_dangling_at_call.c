// expect: error permission @ L23
// mode: c23, c++20
// twin: tests/memory/fnptr_ext_owning_pointer.c
// Pins: record 0076 item 8: the `owning` local still holds the freed pointer when a call through a pointer is called
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

int next(int (*f)(int))
    CERASTES_REQUIRES(f != NULL)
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
  f(1);  // <- here
  if (cache != NULL)
  {
    *cache = 2;
  }
  return 0;
}
