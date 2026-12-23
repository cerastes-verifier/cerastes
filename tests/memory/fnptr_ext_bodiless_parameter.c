// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0076 item 8 (answer 715) (was fnptr_fence_bodiless_parameter.c): a function without a body takes a function pointer: null, and a function, converted at the call
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

int inc(int x)
{
  return x < INT_MAX ? x + 1 : x;
}

void hook(int (*cb)(int))
    CERASTES_ENSURES(true);

void use(void)
{
  hook(NULL);
  hook(inc);
}
