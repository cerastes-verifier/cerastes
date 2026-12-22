// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0076 item 8: two `owning` `static` locals beside a declared-only function: no distinctness assert stands between their blocks
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

void fire(void)
    CERASTES_ENSURES(true);

int next(void)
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
  fire();
  if (a != NULL)
  {
    *a = 3;
  }
  if (b != NULL)
  {
    *b = 4;
  }
  return 0;
}
