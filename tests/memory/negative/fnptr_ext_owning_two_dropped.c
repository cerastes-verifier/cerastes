// expect: error leak @ L35
// mode: c23, c++20
// twin: tests/memory/fnptr_ext_owning_two.c
// Pins: record 0076 item 8: the second local's block after a call through a pointer is its own: freeing the first does not release it
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

int next(int (*f)(int))
    CERASTES_REQUIRES(f != NULL)
{
  CERASTES_OWNING static int* a = NULL;
  CERASTES_OWNING static int* b = NULL;
  if (a == NULL)
  {
    a = (int*)malloc(sizeof(int));
    if (a == NULL)
    {
      return -1;
    }
  }
  *a = 1;
  if (b == NULL)
  {
    b = (int*)malloc(sizeof(int));
    if (b == NULL)
    {
      return -1;
    }
  }
  *b = 2;
  f(1);
  free(a);
  a = NULL;
  b = NULL;  // <- here
  return 0;
}
