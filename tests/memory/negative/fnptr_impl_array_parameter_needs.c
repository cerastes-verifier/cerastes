// expect: error function-type:precondition @ L17
// mode: c23, c++20
// twin: tests/memory/fnptr_impl_array_parameter.c
// Pins: record 0076 item 4, 5: the implementer with an array parameter is proved against the type: it needs a non-null argument
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

int ignore3(int a[3])
    CERASTES_REQUIRES(a != NULL)
{
  return 0;
}

int use(void)
{
  int (*p)(int *) = ignore3;  // <- here
  return p(NULL);
}
