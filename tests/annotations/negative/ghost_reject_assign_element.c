// expect: rejected cerastes-ghost @ L15
// expect: native-ok
// mode: c23, c++20
// twin: tests/annotations/ghost_int_earlier_value.c
// Pins: 0074 item 15: a ghost assignment to an array element (`a[i] = 1`)
// Pre-registered from record 0074 (Part G), before any run: one rejection `cerastes-ghost` at the marked line; the first run may correct an expect line by hand (question 160) with the reason written in this header
#include <cerastes.h>
#include <stddef.h>

int f(int i)
    CERASTES_REQUIRES(0 <= i && i < 3)
{
  (void)i;
  int a[3] = {0, 0, 0};
  CERASTES_GHOST(a[i] = 1);  // <- here
  return a[0];
}
