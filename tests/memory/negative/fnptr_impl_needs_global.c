// expect: error function-type:permission @ L20
// mode: c23, c++20
// twin: tests/memory/fnptr_impl_plain.c
// Pins: record 0076 item 5: an implementer that writes a global the type does not grant
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

static int g = 0;

void bump(void)
    CERASTES_REQUIRES(cerastes_owns(g))
    CERASTES_ENSURES(cerastes_owns(g))
{
  g = g < 1000 ? g + 1 : g;
}

void use(void)
{
  void (*f)(void) = bump;  // <- here
  f();
}
