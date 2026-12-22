// expect: error function-type:precondition @ L19
// mode: c23, c++20
// twin: tests/memory/fnptr_static_array_implementer.c
// Pins: record 0076 items 5, 7: the same owner with a value `requires`: the dispatcher's entry is feasible with the array in it, so the branch still fails
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

int counter(int i)
    CERASTES_REQUIRES(i > 0)
{
  static int a[2] = {0, 0};
  a[0] = i;
  return a[0];
}

int use(int x)
{
  int (*p)(int) = counter;  // <- here
  return p(x);
}
