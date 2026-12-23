// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0076 "Not built" (an `owning` `static` local): the way out the message names, an `owning` file-scope variable that the contracts name, beside calls through a pointer: the holder keeps it across the call
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

CERASTES_OWNING static int* p = NULL;

void keep(void)
    CERASTES_REQUIRES(cerastes_owns(p))
    CERASTES_ENSURES(cerastes_owns(p))
{
  free(p);
  p = NULL;
}

int use(int (*f)(int))
    CERASTES_REQUIRES(f != NULL)
    CERASTES_REQUIRES(cerastes_owns(p))
    CERASTES_ENSURES(cerastes_owns(p))
{
  int v = f(1);
  keep();
  return v;
}
