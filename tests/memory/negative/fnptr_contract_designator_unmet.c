// expect: error precondition @ L27
// mode: c23, c++20
// twin: tests/memory/fnptr_contract_designator.c
// Pins: record 0076 item 4: a caller that passes another function than the one the `requires` names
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

int only_inc(int (*f)(int), int x)
    CERASTES_REQUIRES(f == inc)
{
  return f(x);
}

int use(int x)
{
  return only_inc(dec, x);  // <- here
}
