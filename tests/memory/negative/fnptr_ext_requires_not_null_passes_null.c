// expect: error precondition @ L19
// mode: c23, c++20
// twin: tests/memory/fnptr_ext_requires_not_null.c
// Pins: record 0076 item 8 (answer 715): a null constant does not meet `cb != NULL`
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

int inc(int x)
{
  return x < INT_MAX ? x + 1 : x;
}

void set_hook(int (*cb)(int))
    CERASTES_REQUIRES(cb != NULL);

void use(int (*p)(int))
{
  set_hook(NULL);  // <- here
  if (p != NULL)
  {
    set_hook(p);
  }
}
