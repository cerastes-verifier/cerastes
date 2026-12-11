// expect: rejected cerastes-ghost @ L15
// expect: native-ok
// mode: c23, c++20
// twin: tests/annotations/ghost_int_earlier_value.c
// Pins: 0074 item 15: a ghost assignment to memory (`*p = 1`)
// Pre-registered from record 0074 (Part G), before any run: one rejection `cerastes-ghost` at the marked line; the first run may correct an expect line by hand (question 160) with the reason written in this header
#include <cerastes.h>
#include <stddef.h>

int f(int *p)
    CERASTES_REQUIRES(cerastes_owns(*p))
    CERASTES_ENSURES(cerastes_owns(*p))
{
  (void)p;
  CERASTES_GHOST(*p = 1);  // <- here
  return 0;
}
