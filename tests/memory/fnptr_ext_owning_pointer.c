// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0076 item 8: an `owning` `static` local beside a call through a pointer: the block it holds afterwards is one it holds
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
  f(1);
  if (cache != NULL)
  {
    *cache = 2;
  }
  return 0;
}
