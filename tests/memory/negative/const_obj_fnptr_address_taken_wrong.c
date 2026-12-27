// expect: error check @ L18
// mode: c23, c++20
// twin: tests/memory/const_obj_fnptr_address_taken.c
// Pins: a frozen function pointer whose address is taken keeps the function it was initialized with: it is not null
// Pre-registered from record 0078 item 2 (Part L), before any run
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

int inc(int x)
{
  return x < INT_MAX ? x + 1 : x;
}

int use(void)
{
  int (*const p)(int) = inc; (void)&p;
  CERASTES_CHECK(p == NULL);  // <- here
  return p(1);
}
