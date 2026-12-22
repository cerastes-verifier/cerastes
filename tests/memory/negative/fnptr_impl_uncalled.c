// expect: error function-type:precondition @ L17
// mode: c23, c++20
// twin: tests/memory/fnptr_impl_plain.c
// Pins: record 0076 item 5: the dispatcher is proved for a function that is converted and never called through a pointer
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

int pos(int x)
    CERASTES_REQUIRES(x > 0)
{
  return x;
}

int use(void)
{
  int (*p)(int) = pos;  // <- here
  return p != NULL;
}
