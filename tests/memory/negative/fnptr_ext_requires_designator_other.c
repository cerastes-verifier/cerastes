// expect: error precondition @ L27
// mode: c23, c++20
// twin: tests/memory/fnptr_ext_requires_designator.c
// Pins: record 0076 item 8 (answer 715): another function is not the one the contract names
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

int inc(int x)
{
  return x < INT_MAX ? x + 1 : x;
}

int dec(int x)
{
  return x > INT_MIN ? x - 1 : x;
}

void hook(int (*cb)(int))
    CERASTES_REQUIRES(cb == inc);

void use(void)
{
  hook(inc);
  int (*p)(int) = inc;
  hook(p);
  hook(dec);  // <- here
}
