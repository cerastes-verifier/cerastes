// expect: error function-type:precondition @ L20
// mode: c23, c++20
// twin: tests/memory/fnptr_ext_bodiless_parameter.c
// Pins: record 0076 item 8 (answer 715): a function passed to a function without a body must satisfy the type, as any argument
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

int half(int x)
    CERASTES_REQUIRES(x > 0)
{
  return x / 2;
}

void hook(int (*cb)(int))
    CERASTES_ENSURES(true);

void use(void)
{
  hook(half);  // <- here
}
