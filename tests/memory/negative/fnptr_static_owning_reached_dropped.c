// expect: error leak @ L14
// mode: c23, c++20
// twin: tests/memory/fnptr_static_owning_reached.c
// Pins: record 0076 item 8: the reached owner overwrites its `static` local without `free`
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

static void inner(void)
{
  CERASTES_OWNING static int* p = NULL;
  if (p != NULL)
  {
    p = NULL;  // <- here
  }
}

void keep(void)
{
  inner();
}

int use(int (*f)(int))
    CERASTES_REQUIRES(f != NULL)
{
  return f(1);
}
