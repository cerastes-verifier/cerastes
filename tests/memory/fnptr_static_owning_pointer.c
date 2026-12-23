// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0076 item 8 (was a pin of the refusal): an `owning` `static` local of an exported function, which no contract hands out, beside a call through a pointer
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

int keep(void)
{
  CERASTES_OWNING static int* p = NULL;
  free(p);
  p = NULL;
  return 0;
}

int use(int (*f)(int))
    CERASTES_REQUIRES(f != NULL)
{
  return f(1);
}
