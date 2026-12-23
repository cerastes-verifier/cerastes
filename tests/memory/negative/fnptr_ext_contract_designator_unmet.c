// expect: error function-type:precondition @ L16
// mode: c23, c++20
// twin: tests/memory/fnptr_ext_requires_designator.c
// Pins: record 0076 item 8 (answer 715), item 4: a designator in the contract of a function without a body is a conversion site, the first one in source order: the function must satisfy the type
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

int half(int x)
    CERASTES_REQUIRES(x > 0)
{
  return x / 2;
}

void hook(int (*cb)(int))
    CERASTES_REQUIRES(cb == half);  // <- here

void use(void)
{
  hook(half);
}
