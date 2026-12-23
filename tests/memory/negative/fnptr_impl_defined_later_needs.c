// expect: error function-type:precondition @ L13
// mode: c23, c++20
// twin: tests/memory/fnptr_impl_defined_later.c
// Pins: record 0076 items 4, 5: the contract stands on the definition alone, after the conversion: the dispatcher is proved against it
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

int late(int x);

int use(void)
{
  int (*p)(int) = late;  // <- here
  return p(0);
}

int late(int x)
    CERASTES_REQUIRES(x > 0)
{
  return x;
}
