// expect: error leak @ L14
// mode: c23, c++20
// twin: tests/memory/fnptr_static_owning_pointer.c
// Pins: record 0076 item 8: the `static` local may hold a block on entry: overwriting it without `free` drops it
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

int keep(void)
{
  CERASTES_OWNING static int* p = NULL;
  if (p != NULL)
  {
    p = NULL;  // <- here
  }
  return 0;
}

int use(int (*f)(int))
    CERASTES_REQUIRES(f != NULL)
{
  return f(1);
}
